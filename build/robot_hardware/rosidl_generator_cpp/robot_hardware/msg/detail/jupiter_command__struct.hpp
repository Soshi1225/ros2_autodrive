// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/JupiterCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_command.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__JupiterCommand __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__JupiterCommand __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct JupiterCommand_
{
  using Type = JupiterCommand_<ContainerAllocator>;

  explicit JupiterCommand_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_id = 0;
      this->target_current = 0;
      this->target_rpm = 0;
      this->target_position = 0l;
      this->mode = 0;
    }
  }

  explicit JupiterCommand_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_id = 0;
      this->target_current = 0;
      this->target_rpm = 0;
      this->target_position = 0l;
      this->mode = 0;
    }
  }

  // field types and members
  using _motor_id_type =
    uint8_t;
  _motor_id_type motor_id;
  using _target_current_type =
    int16_t;
  _target_current_type target_current;
  using _target_rpm_type =
    int16_t;
  _target_rpm_type target_rpm;
  using _target_position_type =
    int32_t;
  _target_position_type target_position;
  using _mode_type =
    uint8_t;
  _mode_type mode;

  // setters for named parameter idiom
  Type & set__motor_id(
    const uint8_t & _arg)
  {
    this->motor_id = _arg;
    return *this;
  }
  Type & set__target_current(
    const int16_t & _arg)
  {
    this->target_current = _arg;
    return *this;
  }
  Type & set__target_rpm(
    const int16_t & _arg)
  {
    this->target_rpm = _arg;
    return *this;
  }
  Type & set__target_position(
    const int32_t & _arg)
  {
    this->target_position = _arg;
    return *this;
  }
  Type & set__mode(
    const uint8_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    robot_hardware::msg::JupiterCommand_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::JupiterCommand_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::JupiterCommand_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::JupiterCommand_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__JupiterCommand
    std::shared_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__JupiterCommand
    std::shared_ptr<robot_hardware::msg::JupiterCommand_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const JupiterCommand_ & other) const
  {
    if (this->motor_id != other.motor_id) {
      return false;
    }
    if (this->target_current != other.target_current) {
      return false;
    }
    if (this->target_rpm != other.target_rpm) {
      return false;
    }
    if (this->target_position != other.target_position) {
      return false;
    }
    if (this->mode != other.mode) {
      return false;
    }
    return true;
  }
  bool operator!=(const JupiterCommand_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct JupiterCommand_

// alias to use template instance with default allocator
using JupiterCommand =
  robot_hardware::msg::JupiterCommand_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__STRUCT_HPP_
