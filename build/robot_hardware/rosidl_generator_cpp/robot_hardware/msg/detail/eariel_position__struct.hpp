// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/EarielPosition.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/eariel_position.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__EarielPosition __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__EarielPosition __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct EarielPosition_
{
  using Type = EarielPosition_<ContainerAllocator>;

  explicit EarielPosition_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->x = 0l;
      this->y = 0l;
    }
  }

  explicit EarielPosition_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->x = 0l;
      this->y = 0l;
    }
  }

  // field types and members
  using _x_type =
    int32_t;
  _x_type x;
  using _y_type =
    int32_t;
  _y_type y;

  // setters for named parameter idiom
  Type & set__x(
    const int32_t & _arg)
  {
    this->x = _arg;
    return *this;
  }
  Type & set__y(
    const int32_t & _arg)
  {
    this->y = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    robot_hardware::msg::EarielPosition_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::EarielPosition_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::EarielPosition_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::EarielPosition_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__EarielPosition
    std::shared_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__EarielPosition
    std::shared_ptr<robot_hardware::msg::EarielPosition_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const EarielPosition_ & other) const
  {
    if (this->x != other.x) {
      return false;
    }
    if (this->y != other.y) {
      return false;
    }
    return true;
  }
  bool operator!=(const EarielPosition_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct EarielPosition_

// alias to use template instance with default allocator
using EarielPosition =
  robot_hardware::msg::EarielPosition_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__STRUCT_HPP_
