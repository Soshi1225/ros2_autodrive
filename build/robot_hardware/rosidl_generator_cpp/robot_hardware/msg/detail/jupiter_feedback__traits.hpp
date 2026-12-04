// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_feedback.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__TRAITS_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "robot_hardware/msg/detail/jupiter_feedback__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace robot_hardware
{

namespace msg
{

inline void to_flow_style_yaml(
  const JupiterFeedback & msg,
  std::ostream & out)
{
  out << "{";
  // member: motor_id
  {
    out << "motor_id: ";
    rosidl_generator_traits::value_to_yaml(msg.motor_id, out);
    out << ", ";
  }

  // member: current
  {
    out << "current: ";
    rosidl_generator_traits::value_to_yaml(msg.current, out);
    out << ", ";
  }

  // member: rpm
  {
    out << "rpm: ";
    rosidl_generator_traits::value_to_yaml(msg.rpm, out);
    out << ", ";
  }

  // member: position
  {
    out << "position: ";
    rosidl_generator_traits::value_to_yaml(msg.position, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const JupiterFeedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: motor_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "motor_id: ";
    rosidl_generator_traits::value_to_yaml(msg.motor_id, out);
    out << "\n";
  }

  // member: current
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "current: ";
    rosidl_generator_traits::value_to_yaml(msg.current, out);
    out << "\n";
  }

  // member: rpm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rpm: ";
    rosidl_generator_traits::value_to_yaml(msg.rpm, out);
    out << "\n";
  }

  // member: position
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "position: ";
    rosidl_generator_traits::value_to_yaml(msg.position, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const JupiterFeedback & msg, bool use_flow_style = false)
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
  const robot_hardware::msg::JupiterFeedback & msg,
  std::ostream & out, size_t indentation = 0)
{
  robot_hardware::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use robot_hardware::msg::to_yaml() instead")]]
inline std::string to_yaml(const robot_hardware::msg::JupiterFeedback & msg)
{
  return robot_hardware::msg::to_yaml(msg);
}

template<>
inline const char * data_type<robot_hardware::msg::JupiterFeedback>()
{
  return "robot_hardware::msg::JupiterFeedback";
}

template<>
inline const char * name<robot_hardware::msg::JupiterFeedback>()
{
  return "robot_hardware/msg/JupiterFeedback";
}

template<>
struct has_fixed_size<robot_hardware::msg::JupiterFeedback>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<robot_hardware::msg::JupiterFeedback>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<robot_hardware::msg::JupiterFeedback>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__TRAITS_HPP_
