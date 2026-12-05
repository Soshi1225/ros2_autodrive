// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/PowerBoardFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/power_board_feedback.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/power_board_feedback__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_PowerBoardFeedback_milli_ampere
{
public:
  explicit Init_PowerBoardFeedback_milli_ampere(::robot_hardware::msg::PowerBoardFeedback & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::PowerBoardFeedback milli_ampere(::robot_hardware::msg::PowerBoardFeedback::_milli_ampere_type arg)
  {
    msg_.milli_ampere = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::PowerBoardFeedback msg_;
};

class Init_PowerBoardFeedback_power_status
{
public:
  Init_PowerBoardFeedback_power_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PowerBoardFeedback_milli_ampere power_status(::robot_hardware::msg::PowerBoardFeedback::_power_status_type arg)
  {
    msg_.power_status = std::move(arg);
    return Init_PowerBoardFeedback_milli_ampere(msg_);
  }

private:
  ::robot_hardware::msg::PowerBoardFeedback msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::PowerBoardFeedback>()
{
  return robot_hardware::msg::builder::Init_PowerBoardFeedback_power_status();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__BUILDER_HPP_
