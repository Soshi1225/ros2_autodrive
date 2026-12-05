// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from robot_hardware:msg/PowerBoardFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/power_board_feedback.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__TRAITS_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "robot_hardware/msg/detail/power_board_feedback__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace robot_hardware
{

namespace msg
{

inline void to_flow_style_yaml(
  const PowerBoardFeedback & msg,
  std::ostream & out)
{
  out << "{";
  // member: power_status
  {
    out << "power_status: ";
    rosidl_generator_traits::value_to_yaml(msg.power_status, out);
    out << ", ";
  }

  // member: milli_ampere
  {
    out << "milli_ampere: ";
    rosidl_generator_traits::value_to_yaml(msg.milli_ampere, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PowerBoardFeedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: power_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "power_status: ";
    rosidl_generator_traits::value_to_yaml(msg.power_status, out);
    out << "\n";
  }

  // member: milli_ampere
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "milli_ampere: ";
    rosidl_generator_traits::value_to_yaml(msg.milli_ampere, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PowerBoardFeedback & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace robot_hardware

namespace rosidl_generator_traits
{

[[deprecated("use robot_hardware::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const robot_hardware::msg::PowerBoardFeedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  robot_hardware::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use robot_hardware::msg::to_yaml() instead")]]
inline std::string to_yaml(const robot_hardware::msg::PowerBoardFeedback & msg)
{
  return robot_hardware::msg::to_yaml(msg);
}

template<>
inline const char * data_type<robot_hardware::msg::PowerBoardFeedback>()
{
  return "robot_hardware::msg::PowerBoardFeedback";
}

template<>
inline const char * name<robot_hardware::msg::PowerBoardFeedback>()
{
  return "robot_hardware/msg/PowerBoardFeedback";
}

template<>
struct has_fixed_size<robot_hardware::msg::PowerBoardFeedback>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<robot_hardware::msg::PowerBoardFeedback>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<robot_hardware::msg::PowerBoardFeedback>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__TRAITS_HPP_
