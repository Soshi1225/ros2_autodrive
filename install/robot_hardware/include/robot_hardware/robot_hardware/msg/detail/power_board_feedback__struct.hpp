// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_hardware:msg/PowerBoardFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/power_board_feedback.hpp"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__STRUCT_HPP_
#define ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__robot_hardware__msg__PowerBoardFeedback __attribute__((deprecated))
#else
# define DEPRECATED__robot_hardware__msg__PowerBoardFeedback __declspec(deprecated)
#endif

namespace robot_hardware
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PowerBoardFeedback_
{
  using Type = PowerBoardFeedback_<ContainerAllocator>;

  explicit PowerBoardFeedback_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->power_status = 0;
      this->milli_ampere = 0ul;
    }
  }

  explicit PowerBoardFeedback_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->power_status = 0;
      this->milli_ampere = 0ul;
    }
  }

  // field types and members
  using _power_status_type =
    uint8_t;
  _power_status_type power_status;
  using _milli_ampere_type =
    uint32_t;
  _milli_ampere_type milli_ampere;

  // setters for named parameter idiom
  Type & set__power_status(
    const uint8_t & _arg)
  {
    this->power_status = _arg;
    return *this;
  }
  Type & set__milli_ampere(
    const uint32_t & _arg)
  {
    this->milli_ampere = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_hardware__msg__PowerBoardFeedback
    std::shared_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_hardware__msg__PowerBoardFeedback
    std::shared_ptr<robot_hardware::msg::PowerBoardFeedback_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PowerBoardFeedback_ & other) const
  {
    if (this->power_status != other.power_status) {
      return false;
    }
    if (this->milli_ampere != other.milli_ampere) {
      return false;
    }
    return true;
  }
  bool operator!=(const PowerBoardFeedback_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PowerBoardFeedback_

// alias to use template instance with default allocator
using PowerBoardFeedback =
  robot_hardware::msg::PowerBoardFeedback_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__STRUCT_HPP_
