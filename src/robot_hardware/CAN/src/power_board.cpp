#include "device_can.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "robot_hardware/msg/power_board_feedback.hpp"
#include "std_msgs/msg/bool.hpp"

namespace robot_hardware
{
class PowerBoard final : public rclcpp::Node
{
public:
  explicit PowerBoard(const rclcpp::NodeOptions & options)
  : Node("power_board", options)
  {
    feedback_ = create_publisher<msg::PowerBoardFeedback>("power_board/feedback", 10);
    transmit_ = create_publisher<msg::CanFrame>("can/transmit", 100);
    receive_ = create_subscription<msg::CanFrame>(
      "can/receive", 100, [this](const msg::CanFrame & frame) {
        if (frame.id == 0x120 && standard_data(frame, 5)) {
          msg::PowerBoardFeedback feedback;
          feedback.power_status = frame.data[0];
          feedback.milli_ampere = decode<uint32_t, false>(frame.data.data() + 1);
          feedback_->publish(feedback);
        }
      });
    command_ = create_subscription<std_msgs::msg::Bool>(
      "power_board/set_power", 10, [this](const std_msgs::msg::Bool & command) {
        msg::CanFrame frame;
        frame.id = 0x121;
        frame.dlc = 8;
        frame.data[0] = command.data;
        transmit_->publish(frame);
      });
  }

private:
  rclcpp::Publisher<msg::PowerBoardFeedback>::SharedPtr feedback_;
  rclcpp::Publisher<msg::CanFrame>::SharedPtr transmit_;
  rclcpp::Subscription<msg::CanFrame>::SharedPtr receive_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr command_;
};
}  // namespace robot_hardware

RCLCPP_COMPONENTS_REGISTER_NODE(robot_hardware::PowerBoard)
