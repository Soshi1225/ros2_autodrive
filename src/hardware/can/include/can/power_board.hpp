#ifndef ROBOT_HARDWARE__POWER_BOARD_HPP_
#define ROBOT_HARDWARE__POWER_BOARD_HPP_

#include "interfaces/msg/can_frame.hpp"
#include "interfaces/msg/power_board_feedback.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"

namespace robot_hardware
{
class PowerBoard final : public rclcpp::Node
{
public:
  explicit PowerBoard(const rclcpp::NodeOptions & options);

  void set_power(bool enabled);

private:
  rclcpp::Publisher<interfaces::msg::PowerBoardFeedback>::SharedPtr feedback_;
  rclcpp::Publisher<interfaces::msg::CanFrame>::SharedPtr transmit_;
  rclcpp::Subscription<interfaces::msg::CanFrame>::SharedPtr receive_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr command_;
};
}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__POWER_BOARD_HPP_
