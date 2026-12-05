// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/oberon_encoders.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/oberon_encoders__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_OberonEncoders_enc2
{
public:
  explicit Init_OberonEncoders_enc2(::robot_hardware::msg::OberonEncoders & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::OberonEncoders enc2(::robot_hardware::msg::OberonEncoders::_enc2_type arg)
  {
    msg_.enc2 = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::OberonEncoders msg_;
};

class Init_OberonEncoders_enc1
{
public:
  Init_OberonEncoders_enc1()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_OberonEncoders_enc2 enc1(::robot_hardware::msg::OberonEncoders::_enc1_type arg)
  {
    msg_.enc1 = std::move(arg);
    return Init_OberonEncoders_enc2(msg_);
  }

private:
  ::robot_hardware::msg::OberonEncoders msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::OberonEncoders>()
{
  return robot_hardware::msg::builder::Init_OberonEncoders_enc1();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__BUILDER_HPP_
