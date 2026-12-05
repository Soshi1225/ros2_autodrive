#include <stdexcept>

#include "device_can.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "interfaces/msg/oberon_encoders.hpp"
#include "std_msgs/msg/u_int8.hpp"

namespace robot_hardware
{
class Oberon final : public rclcpp::Node
{
public:
  explicit Oberon(const rclcpp::NodeOptions & options)
  : Node("oberon", options)
  {
    const auto base_id = declare_parameter<int64_t>("base_id", -1);
    const auto dip = declare_parameter<int64_t>("dip", 0);
    if (base_id == -1) {
      return;
    }
    if (base_id < 0 || base_id > 0x7fe || dip < 0 || dip > (0x7fe - base_id) / 16) {
      throw std::invalid_argument("Oberon base_id and dip must keep both CAN IDs in 0x000–0x7ff");
    }

    encoder_id_ = static_cast<uint32_t>(base_id + (dip << 4));
    encoders_ = create_publisher<interfaces::msg::OberonEncoders>("oberon/encoders", 10);
    limit_switches_ = create_publisher<std_msgs::msg::UInt8>("oberon/limit_switches", 10);
    receive_ = create_subscription<interfaces::msg::CanFrame>(
      "can/receive", 100, [this](const interfaces::msg::CanFrame & frame) {
        if (frame.id == encoder_id_ && standard_data(frame, 8)) {
          interfaces::msg::OberonEncoders encoders;
          encoders.enc1 = decode<int32_t, false>(frame.data.data());
          encoders.enc2 = decode<int32_t, false>(frame.data.data() + 4);
          encoders_->publish(encoders);
        } else if (frame.id == encoder_id_ + 1 && standard_data(frame, 1)) {
          std_msgs::msg::UInt8 switches;
          switches.data = frame.data[0];
          limit_switches_->publish(switches);
        }
      });
  }

private:
  uint32_t encoder_id_{0};
  rclcpp::Publisher<interfaces::msg::OberonEncoders>::SharedPtr encoders_;
  rclcpp::Publisher<std_msgs::msg::UInt8>::SharedPtr limit_switches_;
  rclcpp::Subscription<interfaces::msg::CanFrame>::SharedPtr receive_;
};
}  // namespace robot_hardware

RCLCPP_COMPONENTS_REGISTER_NODE(robot_hardware::Oberon)
