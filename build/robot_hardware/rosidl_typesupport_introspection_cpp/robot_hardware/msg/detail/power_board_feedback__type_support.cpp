// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from robot_hardware:msg/PowerBoardFeedback.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "robot_hardware/msg/detail/power_board_feedback__functions.h"
#include "robot_hardware/msg/detail/power_board_feedback__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace robot_hardware
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void PowerBoardFeedback_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) robot_hardware::msg::PowerBoardFeedback(_init);
}

void PowerBoardFeedback_fini_function(void * message_memory)
{
  auto typed_message = static_cast<robot_hardware::msg::PowerBoardFeedback *>(message_memory);
  typed_message->~PowerBoardFeedback();
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember PowerBoardFeedback_message_member_array[2] = {
  {
    "power_status",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware::msg::PowerBoardFeedback, power_status),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "milli_ampere",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware::msg::PowerBoardFeedback, milli_ampere),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers PowerBoardFeedback_message_members = {
  "robot_hardware::msg",  // message namespace
  "PowerBoardFeedback",  // message name
  2,  // number of fields
  sizeof(robot_hardware::msg::PowerBoardFeedback),
  false,  // has_any_key_member_
  PowerBoardFeedback_message_member_array,  // message members
  PowerBoardFeedback_init_function,  // function to initialize message memory (memory has to be allocated)
  PowerBoardFeedback_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t PowerBoardFeedback_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &PowerBoardFeedback_message_members,
  get_message_typesupport_handle_function,
  &robot_hardware__msg__PowerBoardFeedback__get_type_hash,
  &robot_hardware__msg__PowerBoardFeedback__get_type_description,
  &robot_hardware__msg__PowerBoardFeedback__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace robot_hardware


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<robot_hardware::msg::PowerBoardFeedback>()
{
  return &::robot_hardware::msg::rosidl_typesupport_introspection_cpp::PowerBoardFeedback_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, robot_hardware, msg, PowerBoardFeedback)() {
  return &::robot_hardware::msg::rosidl_typesupport_introspection_cpp::PowerBoardFeedback_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
