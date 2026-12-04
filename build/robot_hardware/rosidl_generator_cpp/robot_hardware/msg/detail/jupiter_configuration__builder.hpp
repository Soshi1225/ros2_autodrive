// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_hardware:msg/JupiterConfiguration.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_configuration.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__BUILDER_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_hardware/msg/detail/jupiter_configuration__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_hardware
{

namespace msg
{

namespace builder
{

class Init_JupiterConfiguration_motor_type
{
public:
  explicit Init_JupiterConfiguration_motor_type(::robot_hardware::msg::JupiterConfiguration & msg)
  : msg_(msg)
  {}
  ::robot_hardware::msg::JupiterConfiguration motor_type(::robot_hardware::msg::JupiterConfiguration::_motor_type_type arg)
  {
    msg_.motor_type = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_hardware::msg::JupiterConfiguration msg_;
};

class Init_JupiterConfiguration_kd
{
public:
  explicit Init_JupiterConfiguration_kd(::robot_hardware::msg::JupiterConfiguration & msg)
  : msg_(msg)
  {}
  Init_JupiterConfiguration_motor_type kd(::robot_hardware::msg::JupiterConfiguration::_kd_type arg)
  {
    msg_.kd = std::move(arg);
    return Init_JupiterConfiguration_motor_type(msg_);
  }

private:
  ::robot_hardware::msg::JupiterConfiguration msg_;
};

class Init_JupiterConfiguration_ki
{
public:
  explicit Init_JupiterConfiguration_ki(::robot_hardware::msg::JupiterConfiguration & msg)
  : msg_(msg)
  {}
  Init_JupiterConfiguration_kd ki(::robot_hardware::msg::JupiterConfiguration::_ki_type arg)
  {
    msg_.ki = std::move(arg);
    return Init_JupiterConfiguration_kd(msg_);
  }

private:
  ::robot_hardware::msg::JupiterConfiguration msg_;
};

class Init_JupiterConfiguration_kp
{
public:
  explicit Init_JupiterConfiguration_kp(::robot_hardware::msg::JupiterConfiguration & msg)
  : msg_(msg)
  {}
  Init_JupiterConfiguration_ki kp(::robot_hardware::msg::JupiterConfiguration::_kp_type arg)
  {
    msg_.kp = std::move(arg);
    return Init_JupiterConfiguration_ki(msg_);
  }

private:
  ::robot_hardware::msg::JupiterConfiguration msg_;
};

class Init_JupiterConfiguration_operation
{
public:
  explicit Init_JupiterConfiguration_operation(::robot_hardware::msg::JupiterConfiguration & msg)
  : msg_(msg)
  {}
  Init_JupiterConfiguration_kp operation(::robot_hardware::msg::JupiterConfiguration::_operation_type arg)
  {
    msg_.operation = std::move(arg);
    return Init_JupiterConfiguration_kp(msg_);
  }

private:
  ::robot_hardware::msg::JupiterConfiguration msg_;
};

class Init_JupiterConfiguration_motor_id
{
public:
  Init_JupiterConfiguration_motor_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_JupiterConfiguration_operation motor_id(::robot_hardware::msg::JupiterConfiguration::_motor_id_type arg)
  {
    msg_.motor_id = std::move(arg);
    return Init_JupiterConfiguration_operation(msg_);
  }

private:
  ::robot_hardware::msg::JupiterConfiguration msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_hardware::msg::JupiterConfiguration>()
{
  return robot_hardware::msg::builder::Init_JupiterConfiguration_motor_id();
}

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__BUILDER_HPP_
