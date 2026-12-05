#ifndef ROBOT_HARDWARE__OBERON_HPP_
#define ROBOT_HARDWARE__OBERON_HPP_

#include <cstdint>

#include "interfaces/msg/can_frame.hpp"
#include "interfaces/msg/oberon_encoders.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/u_int8.hpp"

namespace robot_hardware
{
class Oberon final : public rclcpp::Node
{
public:
  explicit Oberon(const rclcpp::NodeOptions & options);

private:
  uint32_t encoder_id_{0};
  rclcpp::Publisher<interfaces::msg::OberonEncoders>::SharedPtr encoders_;
  rclcpp::Publisher<std_msgs::msg::UInt8>::SharedPtr limit_switches_;
  rclcpp::Subscription<interfaces::msg::CanFrame>::SharedPtr receive_;
};
}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__OBERON_HPP_
