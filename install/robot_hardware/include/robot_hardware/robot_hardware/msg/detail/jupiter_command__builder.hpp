// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/JupiterCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_command.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/jupiter_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_JupiterCommand_mode
{
public:
  explicit Init_JupiterCommand_mode(::robot_hardware::msg::JupiterCommand & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::JupiterCommand mode(::robot_hardware::msg::JupiterCommand::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::JupiterCommand msg_;
};

class Init_JupiterCommand_target_position
{
public:
  explicit Init_JupiterCommand_target_position(::robot_hardware::msg::JupiterCommand & msg)
  : msg_(msg)
  {}
  Init_JupiterCommand_mode target_position(::robot_hardware::msg::JupiterCommand::_target_position_type arg)
  {
    msg_.target_position = std::move(arg);
    return Init_JupiterCommand_mode(msg_);
  }

private:
  ::robot_hardware::msg::JupiterCommand msg_;
};

class Init_JupiterCommand_target_rpm
{
public:
  explicit Init_JupiterCommand_target_rpm(::robot_hardware::msg::JupiterCommand & msg)
  : msg_(msg)
  {}
  Init_JupiterCommand_target_position target_rpm(::robot_hardware::msg::JupiterCommand::_target_rpm_type arg)
  {
    msg_.target_rpm = std::move(arg);
    return Init_JupiterCommand_target_position(msg_);
  }

private:
  ::robot_hardware::msg::JupiterCommand msg_;
};

class Init_JupiterCommand_target_current
{
public:
  explicit Init_JupiterCommand_target_current(::robot_hardware::msg::JupiterCommand & msg)
  : msg_(msg)
  {}
  Init_JupiterCommand_target_rpm target_current(::robot_hardware::msg::JupiterCommand::_target_current_type arg)
  {
    msg_.target_current = std::move(arg);
    return Init_JupiterCommand_target_rpm(msg_);
  }

private:
  ::robot_hardware::msg::JupiterCommand msg_;
};

class Init_JupiterCommand_motor_id
{
public:
  Init_JupiterCommand_motor_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_JupiterCommand_target_current motor_id(::robot_hardware::msg::JupiterCommand::_motor_id_type arg)
  {
    msg_.motor_id = std::move(arg);
    return Init_JupiterCommand_target_current(msg_);
  }

private:
  ::robot_hardware::msg::JupiterCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::JupiterCommand>()
{
  return robot_hardware::msg::builder::Init_JupiterCommand_motor_id();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__BUILDER_HPP_
