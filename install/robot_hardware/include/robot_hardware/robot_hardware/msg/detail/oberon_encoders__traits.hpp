// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/oberon_encoders.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__TRAITS_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "robot_hardware/msg/detail/oberon_encoders__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace robot_hardware
{

namespace msg
{

inline void to_flow_style_yaml(
  const OberonEncoders & msg,
  std::ostream & out)
{
  out << "{";
  // member: enc1
  {
    out << "enc1: ";
    rosidl_generator_traits::value_to_yaml(msg.enc1, out);
    out << ", ";
  }

  // member: enc2
  {
    out << "enc2: ";
    rosidl_generator_traits::value_to_yaml(msg.enc2, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const OberonEncoders & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: enc1
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enc1: ";
    rosidl_generator_traits::value_to_yaml(msg.enc1, out);
    out << "\n";
  }

  // member: enc2
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enc2: ";
    rosidl_generator_traits::value_to_yaml(msg.enc2, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const OberonEncoders & msg, bool use_flow_style = false)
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
  const robot_hardware::msg::OberonEncoders & msg,
  std::ostream & out, size_t indentation = 0)
{
  robot_hardware::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use robot_hardware::msg::to_yaml() instead")]]
inline std::string to_yaml(const robot_hardware::msg::OberonEncoders & msg)
{
  return robot_hardware::msg::to_yaml(msg);
}

template<>
inline const char * data_type<robot_hardware::msg::OberonEncoders>()
{
  return "robot_hardware::msg::OberonEncoders";
}

template<>
inline const char * name<robot_hardware::msg::OberonEncoders>()
{
  return "robot_hardware/msg/OberonEncoders";
}

template<>
struct has_fixed_size<robot_hardware::msg::OberonEncoders>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<robot_hardware::msg::OberonEncoders>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<robot_hardware::msg::OberonEncoders>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__TRAITS_HPP_
