#include "navigation_node.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

#include "navigation/robot_model.hpp"

namespace robot_navigation
{
NavigationNode::NavigationNode(const rclcpp::NodeOptions & options)
: Node("navigation", options), tf_buffer_(get_clock()), tf_listener_(tf_buffer_), broadcaster_(*this)
{
  initial_ = {{declare_parameter("initial_x", 3.0), declare_parameter("initial_y", 1.0)},
    declare_parameter("initial_yaw", 0.0)};
  const double clearance_override = declare_parameter("robot_clearance", 0.0);
  if (!finite(initial_) || !std::isfinite(clearance_override) || clearance_override < 0.0) {
    throw std::invalid_argument("Invalid initial pose or robot_clearance");
  }

  load_localization_parameters();
  const int control_period = declare_parameter("control_period_ms", 50);
  load_control_parameters(control_period);

  velocity_ = create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
  plan_pub_ = create_publisher<nav_msgs::msg::Path>(
    "plan", rclcpp::QoS(1).transient_local());
  configure_clearance(clearance_override);
  subscribe_to_navigation_inputs();
  timer_ = create_wall_timer(std::chrono::milliseconds(control_period), [this] {update();});
}

void NavigationNode::load_localization_parameters()
{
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
}

void NavigationNode::load_control_parameters(int control_period)
{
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
}

void NavigationNode::configure_clearance(double clearance_override)
{
  if (clearance_override > 0.0) {
    clearance_ = clearance_override;
    return;
  }
  model_sub_ = create_subscription<std_msgs::msg::String>(
    "robot_description", rclcpp::QoS(1).transient_local(),
    [this](const std_msgs::msg::String & description) {
      urdf::Model model;
      if (!model.initString(description.data)) {
        return;
      }
      const auto radius = footprint_radius(model);
      if (!radius) {
        return;
      }
      clearance_ = *radius + 0.01;
      if (map_) {
        grid_.reset(*map_, clearance_);
        path_.clear();
      }
    });
}

void NavigationNode::subscribe_to_navigation_inputs()
{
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
}

void NavigationNode::publish_path()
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

void NavigationNode::cancel()
{
  goal_.reset();
  speed_ = 0.0;
  path_.clear();
  publish_path();
  velocity_->publish(geometry_msgs::msg::Twist{});
}

void NavigationNode::update()
{
  localize();
  const auto stamp = now();
  publish_map_transform(stamp);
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

  const Point target = lookahead_target(p);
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

void NavigationNode::publish_map_transform(const rclcpp::Time & stamp)
{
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
}

Point NavigationNode::lookahead_target(Point position) const
{
  // Pursue a point on the path, with a shorter lookahead at low speed.
  const Point end = path_[waypoint_];
  const Point start = path_[waypoint_ - 1];
  const Point segment{end.x - start.x, end.y - start.y};
  const double length = std::hypot(segment.x, segment.y);
  Point target = end;
  if (length > 0.0) {
    const double along = ((position.x - start.x) * segment.x + (position.y - start.y) * segment.y) / length;
    const double lookahead = lookahead_distance_ + lookahead_time_ * speed_;
    const double fraction = std::clamp((along + lookahead) / length, 0.0, 1.0);
    const Point candidate{start.x + fraction * segment.x, start.y + fraction * segment.y};
    if (grid_.visible(position, candidate)) {
      target = candidate;
    }
  }
  return target;
}
}  // namespace robot_navigation

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(robot_navigation::NavigationNode)
