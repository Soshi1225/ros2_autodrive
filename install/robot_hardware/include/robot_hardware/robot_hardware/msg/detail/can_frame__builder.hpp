// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/CanFrame.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/can_frame.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__CAN_FRAME__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__CAN_FRAME__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/can_frame__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_CanFrame_data
{
public:
  explicit Init_CanFrame_data(::robot_hardware::msg::CanFrame & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::CanFrame data(::robot_hardware::msg::CanFrame::_data_type arg)
  {
    msg_.data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::CanFrame msg_;
};

class Init_CanFrame_dlc
{
public:
  explicit Init_CanFrame_dlc(::robot_hardware::msg::CanFrame & msg)
  : msg_(msg)
  {}
  Init_CanFrame_data dlc(::robot_hardware::msg::CanFrame::_dlc_type arg)
  {
    msg_.dlc = std::move(arg);
    return Init_CanFrame_data(msg_);
  }

private:
  ::robot_hardware::msg::CanFrame msg_;
};

class Init_CanFrame_is_rtr
{
public:
  explicit Init_CanFrame_is_rtr(::robot_hardware::msg::CanFrame & msg)
  : msg_(msg)
  {}
  Init_CanFrame_dlc is_rtr(::robot_hardware::msg::CanFrame::_is_rtr_type arg)
  {
    msg_.is_rtr = std::move(arg);
    return Init_CanFrame_dlc(msg_);
  }

private:
  ::robot_hardware::msg::CanFrame msg_;
};

class Init_CanFrame_is_extended
{
public:
  explicit Init_CanFrame_is_extended(::robot_hardware::msg::CanFrame & msg)
  : msg_(msg)
  {}
  Init_CanFrame_is_rtr is_extended(::robot_hardware::msg::CanFrame::_is_extended_type arg)
  {
    msg_.is_extended = std::move(arg);
    return Init_CanFrame_is_rtr(msg_);
  }

private:
  ::robot_hardware::msg::CanFrame msg_;
};

class Init_CanFrame_id
{
public:
  Init_CanFrame_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CanFrame_is_extended id(::robot_hardware::msg::CanFrame::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_CanFrame_is_extended(msg_);
  }

private:
  ::robot_hardware::msg::CanFrame msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::CanFrame>()
{
  return robot_hardware::msg::builder::Init_CanFrame_id();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__CAN_FRAME__BUILDER_HPP_
