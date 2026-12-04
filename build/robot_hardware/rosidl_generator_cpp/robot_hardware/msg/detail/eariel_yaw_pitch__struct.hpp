// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/EarielYawPitch.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/eariel_yaw_pitch.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__EarielYawPitch __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__EarielYawPitch __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct EarielYawPitch_
{
  using Type = EarielYawPitch_<ContainerAllocator>;

  explicit EarielYawPitch_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->yaw = 0.0f;
      this->pitch = 0.0f;
    }
  }

  explicit EarielYawPitch_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->yaw = 0.0f;
      this->pitch = 0.0f;
    }
  }

  // field types and members
  using _yaw_type =
    float;
  _yaw_type yaw;
  using _pitch_type =
    float;
  _pitch_type pitch;

  // setters for named parameter idiom
  Type & set__yaw(
    const float & _arg)
  {
    this->yaw = _arg;
    return *this;
  }
  Type & set__pitch(
    const float & _arg)
  {
    this->pitch = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    robot_hardware::msg::EarielYawPitch_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::EarielYawPitch_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::EarielYawPitch_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::EarielYawPitch_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__EarielYawPitch
    std::shared_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__EarielYawPitch
    std::shared_ptr<robot_hardware::msg::EarielYawPitch_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const EarielYawPitch_ & other) const
  {
    if (this->yaw != other.yaw) {
      return false;
    }
    if (this->pitch != other.pitch) {
      return false;
    }
    return true;
  }
  bool operator!=(const EarielYawPitch_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct EarielYawPitch_

// alias to use template instance with default allocator
using EarielYawPitch =
  robot_hardware::msg::EarielYawPitch_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__STRUCT_HPP_
