#include <array>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "can/jupiter.hpp"
#include "device_can.hpp"

namespace robot_hardware
{
Jupiter::Jupiter(const rclcpp::NodeOptions & options)
: Node("jupiter", options)
{
  const auto dip = declare_parameter<int>("dip", 0);
  if (dip < 0 || dip > 0x7f) {
    throw std::invalid_argument("dip must be in [0, 127]");
  }
  offset_ = dip * 0x10;
  command_base_ = read_id("command_base_id", -1, offset_, 7);
  type_id_ = read_id("motor_type_id", -1, offset_, 0);
  pid_id_ = read_id("pid_id", 0x600, offset_, 0);
  feedback_base_ = read_id("feedback_base_id", 0x700, offset_, 8);
  status_id_ = read_id("status_id", -1, 0, 0);
  load_motor_configuration("motor_types", Config::MOTOR_TYPE, type_id_);
  load_motor_configuration("rpm_pid", Config::RPM_PID, pid_id_);
  load_motor_configuration("position_pid", Config::POSITION_PID, pid_id_);

  transmit_ = create_publisher<interfaces::msg::CanFrame>("can/transmit", 100);
  feedback_ = create_publisher<interfaces::msg::JupiterFeedback>("jupiter/feedback", 10);
  status_ = create_publisher<std_msgs::msg::UInt8>("jupiter/overheat_mask", 10);
  receive_ = create_subscription<interfaces::msg::CanFrame>(
    "can/receive", 100, [this](const interfaces::msg::CanFrame & frame) {receive(frame);});
  command_ = create_subscription<interfaces::msg::JupiterCommand>(
    "jupiter/command", 10, [this](const interfaces::msg::JupiterCommand & command) {send(command);});
  configuration_ = create_subscription<interfaces::msg::JupiterConfiguration>(
    "jupiter/configuration", 10,
    [this](const interfaces::msg::JupiterConfiguration & configuration) {configure(configuration);});
}

void Jupiter::load_motor_configuration(const std::string & name, uint8_t operation, int can_id)
{
  const auto values = declare_parameter(name, std::vector<int64_t>{});
  const bool motor_type = operation == Config::MOTOR_TYPE;
  const std::size_t group_size = motor_type ? 2 : 4;
  if (values.size() % group_size != 0 || (!values.empty() && can_id < 0)) {
    throw std::invalid_argument(name + " contains incomplete groups or has no enabled CAN ID");
  }
  std::array<bool, 8> seen{};
  for (std::size_t i = 0; i < values.size(); i += group_size) {
    const auto motor_id = values[i];
    if (motor_id < 1 || motor_id > 8 || seen[motor_id - 1]) {
      throw std::invalid_argument(name + " requires distinct motor IDs in [1, 8]");
    }
    seen[motor_id - 1] = true;
    Config config;
    config.motor_id = static_cast<uint8_t>(motor_id);
    config.operation = operation;
    if (motor_type) {
      if (values[i + 1] < 0 || values[i + 1] > 1) {
        throw std::invalid_argument(name + " requires motor types 0 (M2006) or 1 (M3508)");
      }
      config.motor_type = static_cast<uint8_t>(values[i + 1]);
    } else {
      for (std::size_t gain = i + 1; gain < i + group_size; ++gain) {
        if (values[gain] < std::numeric_limits<int16_t>::min() ||
          values[gain] > std::numeric_limits<int16_t>::max())
        {
          throw std::invalid_argument(name + " gains must fit in a signed 16-bit integer");
        }
      }
      config.kp = static_cast<int16_t>(values[i + 1]);
      config.ki = static_cast<int16_t>(values[i + 2]);
      config.kd = static_cast<int16_t>(values[i + 3]);
    }
    motor_configuration_[motor_id - 1].push_back(config);
  }
}

int Jupiter::read_id(const std::string & name, int default_value, int offset, int last)
{
  const auto id = declare_parameter<int>(name, default_value);
  if (id < -1 || id > 0x7ff - offset - last) {
    throw std::invalid_argument(name + " exceeds the standard CAN ID range");
  }
  return id < 0 ? -1 : id + offset;
}

void Jupiter::receive(const interfaces::msg::CanFrame & frame)
{
  if (!standard_data(frame, 1)) {
    return;
  }
  const auto id = static_cast<int>(frame.id);
  if (feedback_base_ >= 0 && id > feedback_base_ && id <= feedback_base_ + 8) {
    if (frame.dlc != 8) {
      return;
    }
    interfaces::msg::JupiterFeedback feedback;
    feedback.motor_id = id - feedback_base_;
    feedback.current = decode<int16_t, true>(frame.data.data());
    feedback.rpm = decode<int16_t, true>(frame.data.data() + 2);
    feedback.position = decode<int32_t, true>(frame.data.data() + 4);
    feedback_->publish(feedback);
  } else if (id == status_id_) {
    std_msgs::msg::UInt8 mask;
    mask.data = frame.data[0];
    status_->publish(mask);
  }
}

void Jupiter::send(const interfaces::msg::JupiterCommand & command)
{
  if (command_base_ < 0 || command.motor_id < 1 || command.motor_id > 8 || command.mode > 3) {
    RCLCPP_WARN_THROTTLE(
      get_logger(), *get_clock(), 5000, "Jupiter command rejected: check base ID, motor ID and mode");
    return;
  }
  auto & configurations = motor_configuration_[command.motor_id - 1];
  for (const auto & config : configurations) {
    configure(config);
  }
  configurations.clear();
  interfaces::msg::CanFrame frame;
  frame.id = command_base_ + command.motor_id - 1;
  frame.dlc = 8;
  encode_be16(command.target_current, frame.data.data());
  encode_be16(command.target_rpm, frame.data.data() + 2);
  const auto position = static_cast<uint32_t>(command.target_position);
  frame.data[4] = static_cast<uint8_t>(position >> 24);
  frame.data[5] = static_cast<uint8_t>(position >> 16);
  frame.data[6] = static_cast<uint8_t>(position >> 8);
  frame.data[7] = (position & 0x3f) | (command.mode << 6);
  transmit_->publish(frame);
}

void Jupiter::configure(const interfaces::msg::JupiterConfiguration & config)
{
  const bool motor_type = config.operation == Config::MOTOR_TYPE;
  const int id = motor_type ? type_id_ : pid_id_;
  if (id < 0 || config.motor_id < 1 || config.motor_id > 8 ||
    config.operation > Config::MOTOR_TYPE || (motor_type && config.motor_type > 1))
  {
    RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 5000, "Invalid Jupiter configuration");
    return;
  }
  interfaces::msg::CanFrame frame;
  frame.id = id;
  frame.dlc = 8;
  frame.data[0] = config.motor_id;
  frame.data[1] = motor_type ? config.motor_type : config.operation;
  if (config.operation <= Config::POSITION_PID) {
    encode_be16(config.kp, frame.data.data() + 2);
    encode_be16(config.ki, frame.data.data() + 4);
    encode_be16(config.kd, frame.data.data() + 6);
  }
  transmit_->publish(frame);
}
}  // namespace robot_hardware
