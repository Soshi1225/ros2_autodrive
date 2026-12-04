// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_feedback.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__JupiterFeedback __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__JupiterFeedback __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct JupiterFeedback_
{
  using Type = JupiterFeedback_<ContainerAllocator>;

  explicit JupiterFeedback_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_id = 0;
      this->current = 0;
      this->rpm = 0;
      this->position = 0l;
    }
  }

  explicit JupiterFeedback_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->motor_id = 0;
      this->current = 0;
      this->rpm = 0;
      this->position = 0l;
    }
  }

  // field types and members
  using _motor_id_type =
    uint8_t;
  _motor_id_type motor_id;
  using _current_type =
    int16_t;
  _current_type current;
  using _rpm_type =
    int16_t;
  _rpm_type rpm;
  using _position_type =
    int32_t;
  _position_type position;

  // setters for named parameter idiom
  Type & set__motor_id(
    const uint8_t & _arg)
  {
    this->motor_id = _arg;
    return *this;
  }
  Type & set__current(
    const int16_t & _arg)
  {
    this->current = _arg;
    return *this;
  }
  Type & set__rpm(
    const int16_t & _arg)
  {
    this->rpm = _arg;
    return *this;
  }
  Type & set__position(
    const int32_t & _arg)
  {
    this->position = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    robot_hardware::msg::JupiterFeedback_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::JupiterFeedback_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::JupiterFeedback_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::JupiterFeedback_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__JupiterFeedback
    std::shared_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__JupiterFeedback
    std::shared_ptr<robot_hardware::msg::JupiterFeedback_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const JupiterFeedback_ & other) const
  {
    if (this->motor_id != other.motor_id) {
      return false;
    }
    if (this->current != other.current) {
      return false;
    }
    if (this->rpm != other.rpm) {
      return false;
    }
    if (this->position != other.position) {
      return false;
    }
    return true;
  }
  bool operator!=(const JupiterFeedback_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct JupiterFeedback_

// alias to use template instance with default allocator
using JupiterFeedback =
  robot_hardware::msg::JupiterFeedback_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__STRUCT_HPP_
