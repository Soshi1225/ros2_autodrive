#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>

#include "ament_index_cpp/get_package_share_directory.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "navigation/csv_map.hpp"
#include "navigation/robot_model.hpp"
#include "std_msgs/msg/string.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "tf2_ros/transform_broadcaster.h"

namespace
{
constexpr double kPi = 3.14159265358979323846;
constexpr double kMapResolution = 0.05;
constexpr double kScanRangeMin = 0.05;
constexpr double kScanRangeMax = 6.0;
constexpr std::size_t kScanSamples = 360;
}  // namespace

class RvizBaseSim : public rclcpp::Node
{
public:
  explicit RvizBaseSim(const rclcpp::NodeOptions & options)
  : Node("rviz_base_sim", options),
    tf_broadcaster_(std::make_unique<tf2_ros::TransformBroadcaster>(*this)),
    last_update_(steady_clock::now())
  {
    const auto package_share =
      ament_index_cpp::get_package_share_directory("config");
    const auto line_segments_path = declare_parameter<std::string>(
      "line_segments_path", package_share + "/config/map/line_segments.csv");
    const auto circles_path = declare_parameter<std::string>(
      "circles_path", package_share + "/config/map/circles.csv");
    x_ = declare_parameter<double>("initial_x", 3.0);
    y_ = declare_parameter<double>("initial_y", 1.0);
    yaw_ = declare_parameter<double>("initial_yaw", 0.0);

    map_ = std::make_unique<robot_navigation::CsvMap>(
      line_segments_path, circles_path, kMapResolution);
    if (!std::isfinite(x_) || !std::isfinite(y_) || !std::isfinite(yaw_)) {
      throw std::runtime_error("Initial pose parameters must be finite");
    }
    yaw_ = std::atan2(std::sin(yaw_), std::cos(yaw_));
    model_subscription_ = create_subscription<std_msgs::msg::String>(
      "robot_description", rclcpp::QoS(1).transient_local(),
      [this](const std_msgs::msg::String & description) {
        load_robot_model(description.data);
      });

    RCLCPP_INFO(
      get_logger(), "Initial pose: x=%.3f, y=%.3f, yaw=%.3f",
      x_, y_, yaw_);
    RCLCPP_INFO(
      get_logger(), "Loaded CSV map: %zu x %zu cells",
      map_->width(), map_->height());

    odometry_publisher_ =
      create_publisher<nav_msgs::msg::Odometry>("odom", 10);
    scan_publisher_ = create_publisher<sensor_msgs::msg::LaserScan>(
      "scan", rclcpp::QoS(10).reliable());

    cmd_vel_subscription_ = create_subscription<geometry_msgs::msg::Twist>(
      "cmd_vel", 10,
      [this](const geometry_msgs::msg::Twist & command) {update_velocity(command);});
    timer_ = create_wall_timer(
      std::chrono::milliseconds(33),
      [this] {update_odometry();});
    scan_timer_ = create_wall_timer(
      std::chrono::milliseconds(100),
      [this] {publish_scan();});
  }

private:
  using steady_clock = std::chrono::steady_clock;

  void load_robot_model(const std::string & description)
  {
    if (robot_radius_ > 0.0) {
      return;
    }
    urdf::Model model;
    if (!model.initString(description)) {
      RCLCPP_ERROR(get_logger(), "Invalid robot_description URDF");
      return;
    }
    const auto radius = robot_navigation::footprint_radius(model);
    const auto lidar = robot_navigation::from_base(model.getLink("lidar_link"), true);
    if (!radius || !lidar || !map_->position_is_free(x_, y_, *radius)) {
      RCLCPP_ERROR(
        get_logger(),
        "Need a valid base_link footprint, fixed lidar_link, and free initial pose");
      return;
    }
    double roll, pitch;
    lidar->rotation.getRPY(roll, pitch, lidar_yaw_);
    if (std::abs(roll) > 1e-4 || std::abs(pitch) > 1e-4) {
      RCLCPP_ERROR(get_logger(), "lidar_link must have zero roll and pitch in base_link");
      return;
    }
    lidar_x_ = lidar->position.x;
    lidar_y_ = lidar->position.y;
    robot_radius_ = *radius;
    last_update_ = steady_clock::now();
  }

  void update_velocity(const geometry_msgs::msg::Twist & command)
  {
    cmd_vel_ = command;
    last_command_time_ = steady_clock::now();
  }

  void publish_scan()
  {
    if (robot_radius_ <= 0.0) {
      return;
    }
    const double scan_x = x_ + std::cos(yaw_) * lidar_x_ - std::sin(yaw_) * lidar_y_;
    const double scan_y = y_ + std::sin(yaw_) * lidar_x_ + std::cos(yaw_) * lidar_y_;
    sensor_msgs::msg::LaserScan scan;
    scan.header.stamp = get_clock()->now();
    scan.header.frame_id = "lidar_link";
    scan.angle_min = static_cast<float>(-kPi);
    scan.angle_increment = static_cast<float>(
      2.0 * kPi / static_cast<double>(kScanSamples));
    scan.angle_max =
      scan.angle_min + scan.angle_increment * static_cast<float>(kScanSamples - 1);
    scan.scan_time = 0.1F;
    scan.range_min = static_cast<float>(kScanRangeMin);
    scan.range_max = static_cast<float>(kScanRangeMax);
    scan.ranges.resize(kScanSamples, scan.range_max);

    for (std::size_t i = 0; i < kScanSamples; ++i) {
      const double angle = yaw_ + lidar_yaw_ + scan.angle_min + i * scan.angle_increment;
      scan.ranges[i] = static_cast<float>(map_->raycast(
          scan_x, scan_y, std::cos(angle), std::sin(angle),
          kScanRangeMin, kScanRangeMax));
    }
    scan_publisher_->publish(scan);
  }

  void update_odometry()
  {
    if (robot_radius_ <= 0.0) {
      return;
    }
    const auto now = steady_clock::now();
    const double elapsed =
      std::chrono::duration<double>(now - last_update_).count();
    const double dt = std::min(elapsed, 0.1);
    last_update_ = now;

    geometry_msgs::msg::Twist velocity;
    if (std::chrono::duration<double>(now - last_command_time_).count() <= 0.5) {
      velocity = cmd_vel_;
    }

    const double previous_x = x_;
    const double previous_y = y_;
    const double previous_yaw = yaw_;
    advance_pose(velocity, dt);

    geometry_msgs::msg::TransformStamped transform;
    transform.header.stamp = get_clock()->now();
    transform.header.frame_id = "odom";
    transform.child_frame_id = "base_link";
    transform.transform.translation.x = x_;
    transform.transform.translation.y = y_;
    transform.transform.rotation.z = std::sin(yaw_ / 2.0);
    transform.transform.rotation.w = std::cos(yaw_ / 2.0);
    tf_broadcaster_->sendTransform(transform);

    nav_msgs::msg::Odometry odometry;
    odometry.header = transform.header;
    odometry.child_frame_id = "base_link";
    odometry.pose.pose.position.x = x_;
    odometry.pose.pose.position.y = y_;
    odometry.pose.pose.orientation = transform.transform.rotation;
    const double actual_dx = x_ - previous_x;
    const double actual_dy = y_ - previous_y;
    odometry.twist.twist.linear.x =
      (actual_dx * std::cos(previous_yaw) + actual_dy * std::sin(previous_yaw)) / dt;
    odometry.twist.twist.linear.y =
      (-actual_dx * std::sin(previous_yaw) + actual_dy * std::cos(previous_yaw)) / dt;
    odometry.twist.twist.angular.z = velocity.angular.z;
    odometry_publisher_->publish(odometry);
  }

  void advance_pose(const geometry_msgs::msg::Twist & velocity, double dt)
  {
    const double cos_yaw = std::cos(yaw_);
    const double sin_yaw = std::sin(yaw_);
    const double next_x = x_ + (velocity.linear.x * cos_yaw -
      velocity.linear.y * sin_yaw) * dt;
    const double next_y = y_ + (velocity.linear.x * sin_yaw +
      velocity.linear.y * cos_yaw) * dt;
    if (map_->position_is_free(next_x, next_y, robot_radius_)) {
      x_ = next_x;
      y_ = next_y;
    } else {
      if (map_->position_is_free(next_x, y_, robot_radius_)) {
        x_ = next_x;
      }
      if (map_->position_is_free(x_, next_y, robot_radius_)) {
        y_ = next_y;
      }
    }
    const double next_yaw = yaw_ + velocity.angular.z * dt;
    yaw_ = std::atan2(std::sin(next_yaw), std::cos(next_yaw));
  }

  std::unique_ptr<robot_navigation::CsvMap> map_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr
    cmd_vel_subscription_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odometry_publisher_;
  rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr scan_publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::TimerBase::SharedPtr scan_timer_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
  geometry_msgs::msg::Twist cmd_vel_;
  steady_clock::time_point last_command_time_{steady_clock::now()};
  steady_clock::time_point last_update_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr model_subscription_;
  double robot_radius_{0.0};
  double lidar_x_{0.0};
  double lidar_y_{0.0};
  double lidar_yaw_{0.0};
  double x_{3.0};
  double y_{1.0};
  double yaw_{0.0};
};

RCLCPP_COMPONENTS_REGISTER_NODE(RvizBaseSim)
