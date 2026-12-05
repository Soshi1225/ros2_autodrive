#ifndef ROBOT_NAVIGATION__WHEEL_KINEMATICS_HPP_
#define ROBOT_NAVIGATION__WHEEL_KINEMATICS_HPP_

#include <chrono>
#include <string>
#include <vector>

#include "geometry_msgs/msg/twist.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "std_msgs/msg/string.hpp"

namespace robot_navigation
{

struct WheelState
{
  std::string joint_name;
  double position{0.0};
  double velocity{0.0};
  double x{0.0};
  double y{0.0};
  double axis_x{0.0};
  double axis_y{0.0};
  double radius{0.0};
};

class WheelKinematics : public rclcpp::Node
{
public:
  explicit WheelKinematics(const rclcpp::NodeOptions & options);

  void update(const geometry_msgs::msg::Twist & velocity, double dt);
  const std::vector<WheelState> & wheels() const;

private:
  using steady_clock = std::chrono::steady_clock;

  void load_robot_model(const std::string & description);
  void update_command(const geometry_msgs::msg::Twist & command);
  void publish_joint_states();

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_subscription_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_publisher_;
  rclcpp::TimerBase::SharedPtr timer_;

  geometry_msgs::msg::Twist cmd_vel_;
  steady_clock::time_point last_command_time_{steady_clock::now()};
  steady_clock::time_point last_update_{steady_clock::now()};

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr model_subscription_;
  std::vector<WheelState> wheels_;
};

}  // namespace robot_navigation

#endif  // ROBOT_NAVIGATION__WHEEL_KINEMATICS_HPP_
