#include <stdexcept>

#include "main/main.hpp"
#include "rclcpp_components/register_node_macro.hpp"

namespace robot_hardware
{
Main::Main(const rclcpp::NodeOptions & options)
: Node("main", options)
{
  power_button_ = declare_parameter<int64_t>("power_button", 0);
  if (power_button_ < 0) {
    throw std::invalid_argument("power_button must be nonnegative");
  }

  power_board_ = create_publisher<std_msgs::msg::Bool>("power_board/set_power", 10);
  joy_ = create_subscription<sensor_msgs::msg::Joy>(
    "joy", rclcpp::SensorDataQoS(), [this](const sensor_msgs::msg::Joy & joy) {
      update_power(joy);
    });
  init_rpm();
}

void Main::update_power(const sensor_msgs::msg::Joy & joy)
{
  const auto index = static_cast<std::size_t>(power_button_);
  if (index >= joy.buttons.size()) {
    return;
  }
  const bool pressed = joy.buttons[index] != 0;
  if (pressed && !button_pressed_) {
    is_power_ = !is_power_;
    std_msgs::msg::Bool command;
    command.data = is_power_;
    power_board_->publish(command);
  }
  button_pressed_ = pressed;
}
}  // namespace robot_hardware

RCLCPP_COMPONENTS_REGISTER_NODE(robot_hardware::Main)
