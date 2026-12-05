#include <stdexcept>
#include <string>

#include "device_can.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "interfaces/msg/jupiter_command.hpp"
#include "interfaces/msg/jupiter_configuration.hpp"
#include "interfaces/msg/jupiter_feedback.hpp"
#include "std_msgs/msg/u_int8.hpp"

namespace robot_hardware
{
class Jupiter final : public rclcpp::Node
{
public:
  explicit Jupiter(const rclcpp::NodeOptions & options)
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

private:
  int read_id(const std::string & name, int default_value, int offset, int last)
  {
    const auto id = declare_parameter<int>(name, default_value);
    if (id < -1 || id > 0x7ff - offset - last) {
      throw std::invalid_argument(name + " exceeds the standard CAN ID range");
    }
    return id < 0 ? -1 : id + offset;
  }

  void receive(const interfaces::msg::CanFrame & frame)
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

  void send(const interfaces::msg::JupiterCommand & command)
  {
    if (command_base_ < 0 || command.motor_id < 1 || command.motor_id > 8 || command.mode > 3) {
      RCLCPP_WARN_THROTTLE(
        get_logger(), *get_clock(), 5000, "Jupiter command rejected: check base ID, motor ID and mode");
      return;
    }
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

  void configure(const interfaces::msg::JupiterConfiguration & config)
  {
    using Config = interfaces::msg::JupiterConfiguration;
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

  int offset_{};
  int command_base_{};
  int type_id_{};
  int pid_id_{};
  int feedback_base_{};
  int status_id_{};
  rclcpp::Publisher<interfaces::msg::CanFrame>::SharedPtr transmit_;
  rclcpp::Publisher<interfaces::msg::JupiterFeedback>::SharedPtr feedback_;
  rclcpp::Publisher<std_msgs::msg::UInt8>::SharedPtr status_;
  rclcpp::Subscription<interfaces::msg::CanFrame>::SharedPtr receive_;
  rclcpp::Subscription<interfaces::msg::JupiterCommand>::SharedPtr command_;
  rclcpp::Subscription<interfaces::msg::JupiterConfiguration>::SharedPtr configuration_;
};
}  // namespace robot_hardware

RCLCPP_COMPONENTS_REGISTER_NODE(robot_hardware::Jupiter)
