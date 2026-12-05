#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "main/main.hpp"

namespace robot_hardware
{
namespace
{
static constexpr std::size_t kMotorCount = 3;
static constexpr double kRadPerSecToRpm = 60.0 / (2.0 * 3.14159265358979323846);
}  // namespace

void Main::init_rpm()
{
  rpm_mode_ = declare_parameter<int64_t>("jupiter_rpm_mode", -1);
  joint_names_ = declare_parameter<std::vector<std::string>>(
    "wheel_joints", {
      "RoboMaster_M3508_P19_Brushless_DC_Gear_Motor_Non_Cable_1__o26_omuni_01_01_1",
      "RoboMaster_M3508_P19_Brushless_DC_Gear_Motor_Non_Cable_4__o26_omuni_01_01_6",
      "RoboMaster_M3508_P19_Brushless_DC_Gear_Motor_Non_Cable_5__o26_omuni_01_01_7",
    });
  if (rpm_mode_ < -1 || rpm_mode_ > 3 ||
    joint_names_.size() != kMotorCount)
  {
    throw std::invalid_argument(
            "Expected jupiter_rpm_mode in [-1, 3], "
            "and three wheel_joints in motor ID order");
  }
  for (const auto & name : joint_names_) {
    if (name.empty() || std::count(joint_names_.begin(), joint_names_.end(), name) != 1) {
      throw std::invalid_argument("wheel_joints must contain three distinct, nonempty names");
    }
  }

  jupiter_command_ = create_publisher<interfaces::msg::JupiterCommand>("jupiter/command", 10);
  const auto joint_states_topic = declare_parameter<std::string>("joint_states_topic", "joint_states");
  joint_states_ = create_subscription<sensor_msgs::msg::JointState>(
    joint_states_topic, rclcpp::SensorDataQoS(), [this](const sensor_msgs::msg::JointState & state) {
      send_rpm(state);
    });
  if (rpm_mode_ == -1) {
    RCLCPP_WARN(get_logger(), "Set jupiter_rpm_mode to the firmware's RPM mode to enable motor commands");
  }
}

void Main::send_rpm(const sensor_msgs::msg::JointState & state)
{
  if (!is_power_ || rpm_mode_ < 0 || state.name.size() != state.velocity.size()) {
    return;
  }

  std::array<int16_t, kMotorCount> rpm{};
  for (std::size_t i = 0; i < rpm.size(); ++i) {
    const auto joint = std::find(state.name.begin(), state.name.end(), joint_names_[i]);
    if (joint == state.name.end()) {
      return;
    }
    const auto velocity = state.velocity[joint - state.name.begin()];
    if (!std::isfinite(velocity)) {
      return;
    }
    rpm[i] = static_cast<int16_t>(std::lround(std::clamp(
      velocity * kRadPerSecToRpm,
      static_cast<double>(std::numeric_limits<int16_t>::min()),
      static_cast<double>(std::numeric_limits<int16_t>::max()))));
  }

  for (std::size_t i = 0; i < rpm.size(); ++i) {
    interfaces::msg::JupiterCommand command;
    command.motor_id = static_cast<uint8_t>(i + 1);
    command.mode = static_cast<uint8_t>(rpm_mode_);
    command.target_rpm = rpm[i];
    jupiter_command_->publish(command);
  }
}
}  // namespace robot_hardware
