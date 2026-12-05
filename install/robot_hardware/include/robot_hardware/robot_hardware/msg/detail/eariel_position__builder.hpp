// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/EarielPosition.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/eariel_position.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/eariel_position__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_EarielPosition_y
{
public:
  explicit Init_EarielPosition_y(::robot_hardware::msg::EarielPosition & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::EarielPosition y(::robot_hardware::msg::EarielPosition::_y_type arg)
  {
    msg_.y = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::EarielPosition msg_;
};

class Init_EarielPosition_x
{
public:
  Init_EarielPosition_x()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_EarielPosition_y x(::robot_hardware::msg::EarielPosition::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_EarielPosition_y(msg_);
  }

private:
  ::robot_hardware::msg::EarielPosition msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::EarielPosition>()
{
  return robot_hardware::msg::builder::Init_EarielPosition_x();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__BUILDER_HPP_
