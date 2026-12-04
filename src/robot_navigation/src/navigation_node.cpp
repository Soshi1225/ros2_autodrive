#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <memory>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "geometry_msgs/msg/pose_stamped.hpp"
#include "geometry_msgs/msg/pose_with_covariance_stamped.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "nav_msgs/msg/path.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "std_srvs/srv/trigger.hpp"
#include "std_msgs/msg/string.hpp"
#include "robot_navigation/robot_model.hpp"
#include "tf2/time.hpp"
#include "tf2_ros/buffer.hpp"
#include "tf2_ros/transform_broadcaster.hpp"
#include "tf2_ros/transform_listener.hpp"

#include "navigation_grid.hpp"

namespace robot_navigation
{
namespace
{
using Pose = geometry_msgs::msg::Pose;
using Quaternion = geometry_msgs::msg::Quaternion;

struct Pose2
{
  Point position;
  double yaw;
};

double wrap(double yaw)
{
  return std::atan2(std::sin(yaw), std::cos(yaw));
}

Point rotate(Point p, double yaw)
{
  return {p.x * std::cos(yaw) - p.y * std::sin(yaw),
    p.x * std::sin(yaw) + p.y * std::cos(yaw)};
}

double heading(const Quaternion & q)
{
  return std::atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z));
}

Quaternion quaternion(double yaw)
{
  Quaternion q;
  q.z = std::sin(yaw / 2);
  q.w = std::cos(yaw / 2);
  return q;
}

Pose2 planar(const Pose & pose)
{
  return {{pose.position.x, pose.position.y}, heading(pose.orientation)};
}

bool finite(Pose2 p)
{
  return std::isfinite(p.position.x) && std::isfinite(p.position.y) && std::isfinite(p.yaw);
}

Pose2 compose(Pose2 a, Pose2 b)
{
  const Point shift = rotate(b.position, a.yaw);
  return {{a.position.x + shift.x, a.position.y + shift.y}, wrap(a.yaw + b.yaw)};
}

Pose2 inverse(Pose2 p)
{
  return {rotate({-p.position.x, -p.position.y}, -p.yaw), -p.yaw};
}
}  // namespace

class NavigationNode : public rclcpp::Node
{
public:
  NavigationNode()
  : Node("navigation"), tf_buffer_(get_clock()), tf_listener_(tf_buffer_), broadcaster_(*this)
  {
    initial_ = {{declare_parameter("initial_x", 3.0), declare_parameter("initial_y", 1.0)},
      declare_parameter("initial_yaw", 0.0)};
    const double clearance_override = declare_parameter("robot_clearance", 0.0);
    if (!finite(initial_) || !std::isfinite(clearance_override) || clearance_override < 0.0) {
      throw std::invalid_argument("Invalid initial pose or robot_clearance");
    }

    const int count = declare_parameter("localization_particles", 240);
    const int period = declare_parameter("localization_period_ms", 100);
    if (count < 32 || count > 4096 || period < 50 || period > 250) {
      throw std::invalid_argument("Expected 32–4096 localization particles and a 50–250 ms period");
    }
    samples_.resize(count);
    cumulative_.resize(count);
    localization_period_ = std::chrono::milliseconds(period);
    hits_.reserve(90);
    beam_directions_.reserve(90);

    const int control_period = declare_parameter("control_period_ms", 50);
    if (control_period < 10 || control_period > 100) {
      throw std::invalid_argument("control_period_ms must be in [10, 100]");
    }
    const auto positive = [this](const char * name, double default_value) {
        const double value = declare_parameter(name, default_value);
        if (!std::isfinite(value) || value <= 0.0) {
          throw std::invalid_argument(std::string(name) + " must be finite and positive");
        }
        return value;
      };
    max_linear_speed_ = positive("max_linear_speed", 0.45);
    max_angular_speed_ = positive("max_angular_speed", 0.8);
    const double acceleration = positive("linear_acceleration", 0.8);
    speed_increment_ = acceleration * (control_period / 1000.0);
    linear_gain_ = positive("linear_gain", 1.6);
    angular_gain_ = positive("angular_gain", 2.0);
    lookahead_distance_ = positive("lookahead_distance", 0.12);
    lookahead_time_ = declare_parameter("lookahead_time", 0.4);
    if (!std::isfinite(lookahead_time_) || lookahead_time_ < 0.0) {
      throw std::invalid_argument("lookahead_time must be finite and nonnegative");
    }
    waypoint_tolerance_ = positive("waypoint_tolerance", 0.08);
    goal_position_tolerance_ = positive("goal_position_tolerance", 0.05);
    goal_yaw_tolerance_ = positive("goal_yaw_tolerance", 0.06);
    odom_timeout_ = positive("odom_timeout", 0.5);
    scan_timeout_ = positive("scan_timeout", 1.0);

    velocity_ = create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
    plan_pub_ = create_publisher<nav_msgs::msg::Path>(
      "plan", rclcpp::QoS(1).transient_local());
    if (clearance_override > 0.0) {
      clearance_ = clearance_override;
    } else {
      model_sub_ = create_subscription<std_msgs::msg::String>(
        "robot_description", rclcpp::QoS(1).transient_local(),
        [this](const std_msgs::msg::String & description) {
          urdf::Model model;
          if (model.initString(description.data)) {
            const auto radius = footprint_radius(model);
            if (radius) {
              clearance_ = *radius + 0.01;
              if (map_) {
                grid_.reset(*map_, clearance_);
                path_.clear();
              }
            }
          }
        });
    }
    map_sub_ = create_subscription<nav_msgs::msg::OccupancyGrid>(
      "map", rclcpp::QoS(1).transient_local(),
      [this](nav_msgs::msg::OccupancyGrid::ConstSharedPtr message) {
        const auto & map = *message;
        const auto & q = map.info.origin.orientation;
        if (map.header.frame_id != "map" || std::abs(q.x) > 1e-6 ||
          std::abs(q.y) > 1e-6 || std::abs(q.z) > 1e-6 || !grid_.reset(map, clearance_))
        {
          RCLCPP_WARN(get_logger(), "Expected an axis-aligned occupancy grid in map");
          return;
        }
        map_ = std::move(message);
        path_.clear();
        particles_.clear();
        localized_ = false;
      });
    initial_sub_ = create_subscription<geometry_msgs::msg::PoseWithCovarianceStamped>(
      "initialpose", 10,
      [this](const geometry_msgs::msg::PoseWithCovarianceStamped & msg) {
        const Pose2 pose = planar(msg.pose.pose);
        if (msg.header.frame_id == "map" && finite(pose)) {
          initial_ = pose;
          localized_ = false;
          particles_.clear();
          pending_scan_.reset();
          next_localization_ = {};
          cancel();
        }
      });
    goal_sub_ = create_subscription<geometry_msgs::msg::PoseStamped>(
      "goal_pose", 10,
      [this](const geometry_msgs::msg::PoseStamped & msg) {
        const Pose2 goal = planar(msg.pose);
        if (msg.header.frame_id != "map" || !finite(goal)) {
          RCLCPP_WARN(get_logger(), "Expected a finite goal in map");
          return;
        }
        cancel();
        goal_ = goal;
      });
    odom_sub_ = create_subscription<nav_msgs::msg::Odometry>(
      "odom", rclcpp::SensorDataQoS(),
      [this](const nav_msgs::msg::Odometry & msg) {
        const Pose2 odom = planar(msg.pose.pose);
        if (msg.header.frame_id == "odom" && msg.child_frame_id == "base_link" && finite(odom)) {
          odom_ = odom;
          odom_time_ = now();
        }
      });
    scan_sub_ = create_subscription<sensor_msgs::msg::LaserScan>(
      "scan", rclcpp::SensorDataQoS(),
      [this](sensor_msgs::msg::LaserScan::ConstSharedPtr scan) {
        pending_scan_ = std::move(scan);
      });
    stop_service_ = create_service<std_srvs::srv::Trigger>(
      "cancel_navigation",
      [this](const std_srvs::srv::Trigger::Request::SharedPtr,
      std_srvs::srv::Trigger::Response::SharedPtr response) {
        cancel();
        response->success = true;
      });
    timer_ = create_wall_timer(std::chrono::milliseconds(control_period), [this] {update();});
  }

private:
  void localize()
  {
    const auto work_time = std::chrono::steady_clock::now();
    if (!pending_scan_ || !map_ || !odom_ || work_time < next_localization_) {
      return;
    }
    const auto & scan = *pending_scan_;
    const rclcpp::Time scan_stamp(scan.header.stamp);
    if ((now() - scan_stamp).seconds() > 0.5 || scan.ranges.empty() ||
      !std::isfinite(scan.angle_min) || !std::isfinite(scan.angle_increment))
    {
      pending_scan_.reset();
      return;
    }
    Pose2 sensor_in_base;
    Pose2 base_in_odom;
    try {
      const auto mount = tf_buffer_.lookupTransform(
        "base_link", scan.header.frame_id, tf2::TimePointZero).transform;
      sensor_in_base = {{mount.translation.x, mount.translation.y}, heading(mount.rotation)};
      const auto transform = tf_buffer_.lookupTransform(
        "odom", "base_link", scan_stamp).transform;
      base_in_odom = {{transform.translation.x, transform.translation.y},
        heading(transform.rotation)};
    } catch (const tf2::TransformException &) {
      return;
    }

    constexpr std::size_t max_beams = 90;
    const auto beam_count = std::min(max_beams, scan.ranges.size());
    if (beam_range_count_ != scan.ranges.size() || beam_angle_min_ != scan.angle_min ||
      beam_angle_increment_ != scan.angle_increment)
    {
      beam_range_count_ = scan.ranges.size();
      beam_angle_min_ = scan.angle_min;
      beam_angle_increment_ = scan.angle_increment;
      beam_directions_.resize(beam_count);
      for (std::size_t i = 0; i < beam_count; ++i) {
        const auto index = i * beam_range_count_ / beam_count;
        const double angle = beam_angle_min_ + index * beam_angle_increment_;
        beam_directions_[i] = {std::cos(angle), std::sin(angle)};
      }
    }
    hits_.clear();
    const double mount_sin = std::sin(sensor_in_base.yaw);
    const double mount_cos = std::cos(sensor_in_base.yaw);
    for (std::size_t i = 0; i < beam_count; ++i) {
      const double range = scan.ranges[i * beam_range_count_ / beam_count];
      if (std::isfinite(range) && range >= scan.range_min && range < scan.range_max - 0.01) {
        const Point dir = beam_directions_[i];
        hits_.push_back({
          sensor_in_base.position.x + range * (dir.x * mount_cos - dir.y * mount_sin),
          sensor_in_base.position.y + range * (dir.x * mount_sin + dir.y * mount_cos)});
      }
    }
    pending_scan_.reset();
    next_localization_ = work_time + localization_period_ - std::chrono::milliseconds(2);
    if (hits_.size() < 8) {
      return;
    }

    const Pose2 predicted = localized_ ? compose(map_from_odom_, base_in_odom) : initial_;
    const double score_scale = 0.01 / hits_.size();
    const auto score = [&](Pose2 candidate, double sin_yaw, double cos_yaw) {
        if (!grid_.free(grid_.cell(candidate.position))) {
          return -1.0;
        }
        int matches = 0;
        for (const auto hit : hits_) {
          const Point p{
            candidate.position.x + hit.x * cos_yaw - hit.y * sin_yaw,
            candidate.position.y + hit.x * sin_yaw + hit.y * cos_yaw};
          matches += grid_.scan_score(grid_.cell(p));
        }
        return matches * score_scale - 0.15 * std::hypot(
          candidate.position.x - predicted.position.x, candidate.position.y - predicted.position.y) -
          0.1 * std::abs(wrap(candidate.yaw - predicted.yaw));
      };

    const std::size_t count = samples_.size();
    const bool initializing = particles_.empty();
    const Pose2 motion = initializing ? Pose2{} : compose(inverse(previous_scan_odom_), base_in_odom);
    const double distance = std::hypot(motion.position.x, motion.position.y);
    const double position_noise = initializing ? 0.07 : 0.005 + 0.10 * distance;
    const double yaw_noise = initializing ? 0.05 : 0.003 + 0.10 * std::abs(motion.yaw);
    std::normal_distribution<double> normal;
    double weight_sum = 0.0;
    double best_score = -1.0;
    Point mean{};
    double sine = 0.0;
    double cosine = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      Pose2 sample = initializing ? initial_ : compose(particles_[i], motion);
      if (i == 0) {
        sample = predicted;
      } else {
        sample.position.x += position_noise * normal(random_);
        sample.position.y += position_noise * normal(random_);
        sample.yaw = wrap(sample.yaw + yaw_noise * normal(random_));
      }
      samples_[i] = sample;
      const double sample_sin = std::sin(sample.yaw);
      const double sample_cos = std::cos(sample.yaw);
      const double match = score(sample, sample_sin, sample_cos);
      best_score = std::max(best_score, match);
      const double weight = match >= 0.0 ? std::exp(20.0 * match) : 0.0;
      weight_sum += weight;
      cumulative_[i] = weight_sum;
      mean.x += weight * sample.position.x;
      mean.y += weight * sample.position.y;
      sine += weight * sample_sin;
      cosine += weight * sample_cos;
    }
    if (best_score < 0.12) {
      return;
    }

    const Pose2 estimate{{mean.x / weight_sum, mean.y / weight_sum}, std::atan2(sine, cosine)};
    map_from_odom_ = compose(estimate, inverse(base_in_odom));
    localized_ = true;
    scan_time_ = scan_stamp;
    previous_scan_odom_ = base_in_odom;

    const double interval = weight_sum / count;
    const double offset = std::uniform_real_distribution<double>(0.0, interval)(random_);
    particles_.resize(count);
    std::size_t index = 0;
    for (std::size_t i = 0; i < count; ++i) {
      const double threshold = offset + i * interval;
      while (index + 1 < count && cumulative_[index] <= threshold) {
        ++index;
      }
      particles_[i] = samples_[index];
    }
  }

  void publish_path()
  {
    nav_msgs::msg::Path message;
    message.header.frame_id = "map";
    message.header.stamp = now();
    for (const Point point : path_) {
      geometry_msgs::msg::PoseStamped pose;
      pose.header = message.header;
      pose.pose.position.x = point.x;
      pose.pose.position.y = point.y;
      pose.pose.orientation = quaternion(goal_->yaw);
      message.poses.push_back(pose);
    }
    plan_pub_->publish(message);
  }

  void cancel()
  {
    goal_.reset();
    speed_ = 0.0;
    path_.clear();
    publish_path();
    velocity_->publish(geometry_msgs::msg::Twist{});
  }

  void update()
  {
    localize();
    const auto stamp = now();
    if (localized_) {
      geometry_msgs::msg::TransformStamped tf;
      tf.header.stamp = stamp;
      tf.header.frame_id = "map";
      tf.child_frame_id = "odom";
      tf.transform.translation.x = map_from_odom_.position.x;
      tf.transform.translation.y = map_from_odom_.position.y;
      tf.transform.rotation = quaternion(map_from_odom_.yaw);
      broadcaster_.sendTransform(tf);
    }
    if (!goal_) {
      return;
    }
    if (!localized_ || !odom_ || (stamp - odom_time_).seconds() > odom_timeout_ ||
      (stamp - scan_time_).seconds() > scan_timeout_)
    {
      speed_ = 0.0;
      velocity_->publish(geometry_msgs::msg::Twist{});
      return;
    }

    const Pose2 current = compose(map_from_odom_, *odom_);
    const Point p = current.position;
    if (path_.empty() || !grid_.visible(p, path_[waypoint_])) {
      path_ = grid_.plan(p, goal_->position);
      if (path_.empty()) {
        RCLCPP_WARN(get_logger(), "No traversable path to the goal");
        cancel();
        return;
      }
      waypoint_ = 1;
      publish_path();
    }
    // Advance near the end of a segment once the next waypoint is reachable.
    if (waypoint_ + 1 < path_.size() &&
      std::hypot(path_[waypoint_].x - p.x, path_[waypoint_].y - p.y) < waypoint_tolerance_ &&
      grid_.visible(p, path_[waypoint_ + 1]))
    {
      ++waypoint_;
    }

    // Pursue a point on the path, with a shorter lookahead at low speed.
    const Point end = path_[waypoint_];
    const Point start = path_[waypoint_ - 1];
    const Point segment{end.x - start.x, end.y - start.y};
    const double length = std::hypot(segment.x, segment.y);
    Point target = end;
    if (length > 0.0) {
      const double along = ((p.x - start.x) * segment.x + (p.y - start.y) * segment.y) / length;
      const double lookahead = lookahead_distance_ + lookahead_time_ * speed_;
      const double fraction = std::clamp((along + lookahead) / length, 0.0, 1.0);
      const Point candidate{start.x + fraction * segment.x, start.y + fraction * segment.y};
      if (grid_.visible(p, candidate)) {
        target = candidate;
      }
    }
    const double distance = std::hypot(target.x - p.x, target.y - p.y);
    const double remaining = std::hypot(goal_->position.x - p.x, goal_->position.y - p.y);
    const double yaw_error = wrap(goal_->yaw - current.yaw);
    geometry_msgs::msg::Twist command;
    if (waypoint_ + 1 == path_.size() && remaining < goal_position_tolerance_) {
      if (std::abs(yaw_error) < goal_yaw_tolerance_) {
        RCLCPP_INFO(get_logger(), "Goal reached");
        cancel();
        return;
      }
      command.angular.z = std::clamp(angular_gain_ * yaw_error, -max_angular_speed_, max_angular_speed_);
    } else {
      const Point local = rotate({target.x - p.x, target.y - p.y}, -current.yaw);
      const double target_speed = std::min(max_linear_speed_, linear_gain_ * distance);
      const double scale = distance > 0.0 ? std::min(target_speed, speed_ + speed_increment_) / distance : 0.0;
      command.linear.x = local.x * scale;
      command.linear.y = local.y * scale;
    }
    speed_ = std::hypot(command.linear.x, command.linear.y);
    velocity_->publish(command);
  }

  NavigationGrid grid_;
  Pose2 initial_{};
  Pose2 map_from_odom_{};
  Pose2 previous_scan_odom_{};
  std::vector<Pose2> particles_;
  std::vector<Pose2> samples_;
  std::vector<double> cumulative_;
  std::vector<Point> beam_directions_;
  std::vector<Point> hits_;
  std::size_t beam_range_count_{0};
  float beam_angle_min_{0};
  float beam_angle_increment_{0};
  std::chrono::milliseconds localization_period_{100};
  std::chrono::steady_clock::time_point next_localization_{};
  std::mt19937 random_{std::random_device{}()};
  sensor_msgs::msg::LaserScan::ConstSharedPtr pending_scan_;
  double max_linear_speed_{};
  double max_angular_speed_{};
  double speed_increment_{};
  double linear_gain_{};
  double angular_gain_{};
  double lookahead_distance_{};
  double lookahead_time_{};
  double waypoint_tolerance_{};
  double goal_position_tolerance_{};
  double goal_yaw_tolerance_{};
  double odom_timeout_{};
  double scan_timeout_{};
  double speed_{0.0};
  double clearance_{0.23};
  nav_msgs::msg::OccupancyGrid::ConstSharedPtr map_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr model_sub_;
  bool localized_{false};
  std::optional<Pose2> odom_;
  std::optional<Pose2> goal_;
  rclcpp::Time odom_time_{0, 0, RCL_ROS_TIME};
  rclcpp::Time scan_time_{0, 0, RCL_ROS_TIME};
  std::vector<Point> path_;
  std::size_t waypoint_{0};

  tf2_ros::Buffer tf_buffer_;
  tf2_ros::TransformListener tf_listener_;
  tf2_ros::TransformBroadcaster broadcaster_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr velocity_;
  rclcpp::Publisher<nav_msgs::msg::Path>::SharedPtr plan_pub_;
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr initial_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr goal_sub_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr stop_service_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace robot_navigation

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<robot_navigation::NavigationNode>());
  rclcpp::shutdown();
  return 0;
}
