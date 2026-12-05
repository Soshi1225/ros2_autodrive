// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/EarielYawPitch.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/eariel_yaw_pitch.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/eariel_yaw_pitch__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_EarielYawPitch_pitch
{
public:
  explicit Init_EarielYawPitch_pitch(::robot_hardware::msg::EarielYawPitch & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::EarielYawPitch pitch(::robot_hardware::msg::EarielYawPitch::_pitch_type arg)
  {
    msg_.pitch = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::EarielYawPitch msg_;
};

class Init_EarielYawPitch_yaw
{
public:
  Init_EarielYawPitch_yaw()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_EarielYawPitch_pitch yaw(::robot_hardware::msg::EarielYawPitch::_yaw_type arg)
  {
    msg_.yaw = std::move(arg);
    return Init_EarielYawPitch_pitch(msg_);
  }

private:
  ::robot_hardware::msg::EarielYawPitch msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::EarielYawPitch>()
{
  return robot_hardware::msg::builder::Init_EarielYawPitch_yaw();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__BUILDER_HPP_
