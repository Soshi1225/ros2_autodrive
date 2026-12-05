#ifndef ROBOT_HARDWARE__JUPITER_HPP_
#define ROBOT_HARDWARE__JUPITER_HPP_

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "interfaces/msg/can_frame.hpp"
#include "interfaces/msg/jupiter_command.hpp"
#include "interfaces/msg/jupiter_configuration.hpp"
#include "interfaces/msg/jupiter_feedback.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/u_int8.hpp"

namespace robot_hardware
{
class Jupiter final : public rclcpp::Node
{
public:
  explicit Jupiter(const rclcpp::NodeOptions & options);

  void send(const interfaces::msg::JupiterCommand & command);
  void configure(const interfaces::msg::JupiterConfiguration & config);

private:
  using Config = interfaces::msg::JupiterConfiguration;
  void load_motor_configuration(const std::string & name, uint8_t operation, int can_id);
  int read_id(const std::string & name, int default_value, int offset, int last);
  void receive(const interfaces::msg::CanFrame & frame);
  int offset_{};
  int command_base_{};
  int type_id_{};
  int pid_id_{};
  int feedback_base_{};
  int status_id_{};
  std::array<std::vector<Config>, 8> motor_configuration_{};
  rclcpp::Publisher<interfaces::msg::CanFrame>::SharedPtr transmit_;
  rclcpp::Publisher<interfaces::msg::JupiterFeedback>::SharedPtr feedback_;
  rclcpp::Publisher<std_msgs::msg::UInt8>::SharedPtr status_;
  rclcpp::Subscription<interfaces::msg::CanFrame>::SharedPtr receive_;
  rclcpp::Subscription<interfaces::msg::JupiterCommand>::SharedPtr command_;
  rclcpp::Subscription<interfaces::msg::JupiterConfiguration>::SharedPtr configuration_;
};
}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__JUPITER_HPP_
