// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_feedback.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/jupiter_feedback__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_JupiterFeedback_position
{
public:
  explicit Init_JupiterFeedback_position(::robot_hardware::msg::JupiterFeedback & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::JupiterFeedback position(::robot_hardware::msg::JupiterFeedback::_position_type arg)
  {
    msg_.position = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::JupiterFeedback msg_;
};

class Init_JupiterFeedback_rpm
{
public:
  explicit Init_JupiterFeedback_rpm(::robot_hardware::msg::JupiterFeedback & msg)
  : msg_(msg)
  {}
  Init_JupiterFeedback_position rpm(::robot_hardware::msg::JupiterFeedback::_rpm_type arg)
  {
    msg_.rpm = std::move(arg);
    return Init_JupiterFeedback_position(msg_);
  }

private:
  ::robot_hardware::msg::JupiterFeedback msg_;
};

class Init_JupiterFeedback_current
{
public:
  explicit Init_JupiterFeedback_current(::robot_hardware::msg::JupiterFeedback & msg)
  : msg_(msg)
  {}
  Init_JupiterFeedback_rpm current(::robot_hardware::msg::JupiterFeedback::_current_type arg)
  {
    msg_.current = std::move(arg);
    return Init_JupiterFeedback_rpm(msg_);
  }

private:
  ::robot_hardware::msg::JupiterFeedback msg_;
};

class Init_JupiterFeedback_motor_id
{
public:
  Init_JupiterFeedback_motor_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_JupiterFeedback_current motor_id(::robot_hardware::msg::JupiterFeedback::_motor_id_type arg)
  {
    msg_.motor_id = std::move(arg);
    return Init_JupiterFeedback_current(msg_);
  }

private:
  ::robot_hardware::msg::JupiterFeedback msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::JupiterFeedback>()
{
  return robot_hardware::msg::builder::Init_JupiterFeedback_motor_id();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__BUILDER_HPP_
