#include "can/power_board.hpp"
#include "device_can.hpp"

namespace robot_hardware
{
namespace
{
constexpr uint32_t kFeedbackId = 0x120;
constexpr uint32_t kCommandId = 0x121;
}  // namespace

PowerBoard::PowerBoard(const rclcpp::NodeOptions & options)
: Node("power_board", options)
{
  feedback_ = create_publisher<interfaces::msg::PowerBoardFeedback>("power_board/feedback", 10);
  transmit_ = create_publisher<interfaces::msg::CanFrame>("can/transmit", 100);
  receive_ = create_subscription<interfaces::msg::CanFrame>(
    "can/receive", 100, [this](const interfaces::msg::CanFrame & frame) {
      if (frame.id == kFeedbackId && standard_data(frame, 5)) {
        interfaces::msg::PowerBoardFeedback feedback;
        feedback.power_status = frame.data[0];
        feedback.milli_ampere = decode<uint32_t, false>(frame.data.data() + 1);
        feedback_->publish(feedback);
      }
    });
  command_ = create_subscription<std_msgs::msg::Bool>(
    "power_board/set_power", 10, [this](const std_msgs::msg::Bool & command) {
      set_power(command.data);
    });
}

void PowerBoard::set_power(bool enabled)
{
  interfaces::msg::CanFrame frame;
  frame.id = kCommandId;
  frame.dlc = 8;
  frame.data[0] = enabled;
  transmit_->publish(frame);
}
}  // namespace robot_hardware
