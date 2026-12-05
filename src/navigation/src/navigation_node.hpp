#ifndef NAVIGATION__NAVIGATION_NODE_HPP_
#define NAVIGATION__NAVIGATION_NODE_HPP_

#include <chrono>
#include <memory>
#include <optional>
#include <random>
#include <vector>

#include "geometry_msgs/msg/pose_stamped.hpp"
#include "geometry_msgs/msg/pose_with_covariance_stamped.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "nav_msgs/msg/path.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "std_srvs/srv/trigger.hpp"
#include "std_msgs/msg/string.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_broadcaster.h"
#include "tf2_ros/transform_listener.h"

#include "planar_pose.hpp"

namespace robot_navigation
{
class NavigationNode : public rclcpp::Node
{
public:
  explicit NavigationNode(const rclcpp::NodeOptions & options);

private:
  void load_localization_parameters();
  void load_control_parameters(int control_period);
  void configure_clearance(double clearance_override);
  void subscribe_to_navigation_inputs();
  void localize();
  void collect_scan_hits(const sensor_msgs::msg::LaserScan & scan, Pose2 sensor_in_base);
  void update_particles(Pose2 base_in_odom, const rclcpp::Time & scan_stamp);
  void resample_particles(double weight_sum);
  void publish_path();
  void cancel();
  void update();
  void publish_map_transform(const rclcpp::Time & stamp);
  Point lookahead_target(Point position) const;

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

#endif  // NAVIGATION__NAVIGATION_NODE_HPP_
