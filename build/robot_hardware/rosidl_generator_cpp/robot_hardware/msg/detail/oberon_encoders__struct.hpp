// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/oberon_encoders.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__OberonEncoders __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__OberonEncoders __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct OberonEncoders_
{
  using Type = OberonEncoders_<ContainerAllocator>;

  explicit OberonEncoders_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->enc1 = 0l;
      this->enc2 = 0l;
    }
  }

  explicit OberonEncoders_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->enc1 = 0l;
      this->enc2 = 0l;
    }
  }

  // field types and members
  using _enc1_type =
    int32_t;
  _enc1_type enc1;
  using _enc2_type =
    int32_t;
  _enc2_type enc2;

  // setters for named parameter idiom
  Type & set__enc1(
    const int32_t & _arg)
  {
    this->enc1 = _arg;
    return *this;
  }
  Type & set__enc2(
    const int32_t & _arg)
  {
    this->enc2 = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    robot_hardware::msg::OberonEncoders_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::OberonEncoders_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::OberonEncoders_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::OberonEncoders_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__OberonEncoders
    std::shared_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__OberonEncoders
    std::shared_ptr<robot_hardware::msg::OberonEncoders_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const OberonEncoders_ & other) const
  {
    if (this->enc1 != other.enc1) {
      return false;
    }
    if (this->enc2 != other.enc2) {
      return false;
    }
    return true;
  }
  bool operator!=(const OberonEncoders_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct OberonEncoders_

// alias to use template instance with default allocator
using OberonEncoders =
  robot_hardware::msg::OberonEncoders_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__STRUCT_HPP_
