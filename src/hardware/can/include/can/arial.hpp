#ifndef ROBOT_HARDWARE__ARIAL_HPP_
#define ROBOT_HARDWARE__ARIAL_HPP_

#include "interfaces/msg/arial_position.hpp"
#include "interfaces/msg/arial_yaw_pitch.hpp"
#include "interfaces/msg/can_frame.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

namespace robot_hardware
{
class Arial final : public rclcpp::Node
{
public:
  explicit Arial(const rclcpp::NodeOptions & options);

private:
  void receive(const interfaces::msg::CanFrame & frame);

  rclcpp::Subscription<interfaces::msg::CanFrame>::SharedPtr receive_;
  rclcpp::Publisher<interfaces::msg::ArialPosition>::SharedPtr position_;
  rclcpp::Publisher<interfaces::msg::ArialYawPitch>::SharedPtr yaw_pitch_;
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr roll_;
};
}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__ARIAL_HPP_
