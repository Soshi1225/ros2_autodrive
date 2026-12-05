#ifndef MAIN__MAIN_HPP_
#define MAIN__MAIN_HPP_

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "interfaces/msg/jupiter_command.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "std_msgs/msg/bool.hpp"

namespace robot_hardware
{
class Main final : public rclcpp::Node
{
public:
  explicit Main(const rclcpp::NodeOptions & options);

private:
  static constexpr std::size_t kWheelCount = 3;

  struct Wheel
  {
    std::string joint;
    uint8_t motor_id{};
    rclcpp::Publisher<interfaces::msg::JupiterCommand>::SharedPtr command;
  };

  void init_rpm();
  void update_power(const sensor_msgs::msg::Joy & joy);
  void send_rpm(const sensor_msgs::msg::JointState & state);

  int64_t power_button_{};
  int64_t rpm_mode_{};
  std::array<Wheel, kWheelCount> wheels_;
  bool is_power_{false};
  bool button_pressed_{false};
  rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_;
  rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr joint_states_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr power_board_;
};
}  // namespace robot_hardware

#endif  // MAIN__MAIN_HPP_
