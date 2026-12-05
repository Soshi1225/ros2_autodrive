#include <cmath>
#include <limits>

#include "can/arial.hpp"
#include "device_can.hpp"

namespace robot_hardware
{
namespace
{
constexpr uint32_t kPositionId = 0x103;
constexpr uint32_t kYawPitchId = 0x104;
constexpr uint32_t kRollId = 0x105;
}  // namespace

Arial::Arial(const rclcpp::NodeOptions & options)
: Node("arial", options)
{
  static_assert(std::numeric_limits<float>::is_iec559 && sizeof(float) == 4);
  position_ = create_publisher<interfaces::msg::ArialPosition>("arial/position", 10);
  yaw_pitch_ = create_publisher<interfaces::msg::ArialYawPitch>("arial/yaw_pitch", 10);
  roll_ = create_publisher<std_msgs::msg::Float32>("arial/roll", 10);
  receive_ = create_subscription<interfaces::msg::CanFrame>(
    "can/receive", 100, [this](const interfaces::msg::CanFrame & frame) {receive(frame);});
}

void Arial::receive(const interfaces::msg::CanFrame & frame)
{
  switch (frame.id) {
    case kPositionId:
      if (standard_data(frame, 8)) {
        interfaces::msg::ArialPosition value;
        value.x = decode<int32_t, false>(frame.data.data());
        value.y = decode<int32_t, false>(frame.data.data() + 4);
        position_->publish(value);
      }
      break;
    case kYawPitchId:
      if (standard_data(frame, 8)) {
        interfaces::msg::ArialYawPitch value;
        value.yaw = decode<float, false>(frame.data.data());
        value.pitch = decode<float, false>(frame.data.data() + 4);
        if (std::isfinite(value.yaw) && std::isfinite(value.pitch)) {
          yaw_pitch_->publish(value);
        }
      }
      break;
    case kRollId:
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
}  // namespace robot_hardware
