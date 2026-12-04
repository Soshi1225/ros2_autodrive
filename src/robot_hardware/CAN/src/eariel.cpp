#include <cmath>
#include <limits>

#include "device_can.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "robot_hardware/msg/eariel_position.hpp"
#include "robot_hardware/msg/eariel_yaw_pitch.hpp"
#include "std_msgs/msg/float32.hpp"

namespace robot_hardware
{
class Eariel final : public rclcpp::Node
{
public:
  explicit Eariel(const rclcpp::NodeOptions & options)
  : Node("eariel", options)
  {
    static_assert(std::numeric_limits<float>::is_iec559 && sizeof(float) == 4);
    position_ = create_publisher<msg::EarielPosition>("eariel/position", 10);
    yaw_pitch_ = create_publisher<msg::EarielYawPitch>("eariel/yaw_pitch", 10);
    roll_ = create_publisher<std_msgs::msg::Float32>("eariel/roll", 10);
    receive_ = create_subscription<msg::CanFrame>(
      "can/receive", 100, [this](const msg::CanFrame & frame) {receive(frame);});
  }

private:
  void receive(const msg::CanFrame & frame)
  {
    switch (frame.id) {
      case 0x103:
        if (standard_data(frame, 8)) {
          msg::EarielPosition value;
          value.x = decode<int32_t, false>(frame.data.data());
          value.y = decode<int32_t, false>(frame.data.data() + 4);
          position_->publish(value);
        }
        break;
      case 0x104:
        if (standard_data(frame, 8)) {
          msg::EarielYawPitch value;
          value.yaw = decode<float, false>(frame.data.data());
          value.pitch = decode<float, false>(frame.data.data() + 4);
          if (std::isfinite(value.yaw) && std::isfinite(value.pitch)) {
            yaw_pitch_->publish(value);
          }
        }
        break;
      case 0x105:
        if (standard_data(frame, 4)) {
          std_msgs::msg::Float32 value;
          value.data = decode<float, false>(frame.data.data());
          if (std::isfinite(value.data)) {
            roll_->publish(value);
          }
        }
        break;
    }
  }

  rclcpp::Subscription<msg::CanFrame>::SharedPtr receive_;
  rclcpp::Publisher<msg::EarielPosition>::SharedPtr position_;
  rclcpp::Publisher<msg::EarielYawPitch>::SharedPtr yaw_pitch_;
  rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr roll_;
};
}  // namespace robot_hardware

RCLCPP_COMPONENTS_REGISTER_NODE(robot_hardware::Eariel)
