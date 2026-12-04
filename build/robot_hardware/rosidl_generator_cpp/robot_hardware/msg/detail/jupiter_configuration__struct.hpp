// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/JupiterConfiguration.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_configuration.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__JupiterConfiguration __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__JupiterConfiguration __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct JupiterConfiguration_
{
  using Type = JupiterConfiguration_<ContainerAllocator>;

  explicit JupiterConfiguration_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_id = 0;
      this->operation = 0;
      this->kp = 0;
      this->ki = 0;
      this->kd = 0;
      this->motor_type = 0;
    }
  }

  explicit JupiterConfiguration_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_id = 0;
      this->operation = 0;
      this->kp = 0;
      this->ki = 0;
      this->kd = 0;
      this->motor_type = 0;
    }
  }

  // field types and members
  using _motor_id_type =
    uint8_t;
  _motor_id_type motor_id;
  using _operation_type =
    uint8_t;
  _operation_type operation;
  using _kp_type =
    int16_t;
  _kp_type kp;
  using _ki_type =
    int16_t;
  _ki_type ki;
  using _kd_type =
    int16_t;
  _kd_type kd;
  using _motor_type_type =
    uint8_t;
  _motor_type_type motor_type;

  // setters for named parameter idiom
  Type & set__motor_id(
    const uint8_t & _arg)
  {
    this->motor_id = _arg;
    return *this;
  }
  Type & set__operation(
    const uint8_t & _arg)
  {
    this->operation = _arg;
    return *this;
  }
  Type & set__kp(
    const int16_t & _arg)
  {
    this->kp = _arg;
    return *this;
  }
  Type & set__ki(
    const int16_t & _arg)
  {
    this->ki = _arg;
    return *this;
  }
  Type & set__kd(
    const int16_t & _arg)
  {
    this->kd = _arg;
    return *this;
  }
  Type & set__motor_type(
    const uint8_t & _arg)
  {
    this->motor_type = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t RPM_PID =
    0u;
  static constexpr uint8_t POSITION_PID =
    1u;
  static constexpr uint8_t RESET_POSITION =
    2u;
  static constexpr uint8_t MOTOR_TYPE =
    3u;

  // pointer types
  using RawPtr =
    robot_hardware::msg::JupiterConfiguration_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::JupiterConfiguration_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::JupiterConfiguration_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::JupiterConfiguration_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__JupiterConfiguration
    std::shared_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__JupiterConfiguration
    std::shared_ptr<robot_hardware::msg::JupiterConfiguration_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const JupiterConfiguration_ & other) const
  {
    if (this->motor_id != other.motor_id) {
      return false;
    }
    if (this->operation != other.operation) {
      return false;
    }
    if (this->kp != other.kp) {
      return false;
    }
    if (this->ki != other.ki) {
      return false;
    }
    if (this->kd != other.kd) {
      return false;
    }
    if (this->motor_type != other.motor_type) {
      return false;
    }
    return true;
  }
  bool operator!=(const JupiterConfiguration_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct JupiterConfiguration_

// alias to use template instance with default allocator
using JupiterConfiguration =
  robot_hardware::msg::JupiterConfiguration_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t JupiterConfiguration_<ContainerAllocator>::RPM_PID;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t JupiterConfiguration_<ContainerAllocator>::POSITION_PID;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t JupiterConfiguration_<ContainerAllocator>::RESET_POSITION;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t JupiterConfiguration_<ContainerAllocator>::MOTOR_TYPE;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__STRUCT_HPP_
