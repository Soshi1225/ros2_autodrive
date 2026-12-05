// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from robot_hardware:msg/EarielYawPitch.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "robot_hardware/msg/detail/eariel_yaw_pitch__functions.h"
#include "robot_hardware/msg/detail/eariel_yaw_pitch__struct.hpp"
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

void EarielYawPitch_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) robot_hardware::msg::EarielYawPitch(_init);
}

void EarielYawPitch_fini_function(void * message_memory)
{
  auto typed_message = static_cast<robot_hardware::msg::EarielYawPitch *>(message_memory);
  typed_message->~EarielYawPitch();
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember EarielYawPitch_message_member_array[2] = {
  {
    "yaw",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware::msg::EarielYawPitch, yaw),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "pitch",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware::msg::EarielYawPitch, pitch),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers EarielYawPitch_message_members = {
  "robot_hardware::msg",  // message namespace
  "EarielYawPitch",  // message name
  2,  // number of fields
  sizeof(robot_hardware::msg::EarielYawPitch),
  false,  // has_any_key_member_
  EarielYawPitch_message_member_array,  // message members
  EarielYawPitch_init_function,  // function to initialize message memory (memory has to be allocated)
  EarielYawPitch_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t EarielYawPitch_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &EarielYawPitch_message_members,
  get_message_typesupport_handle_function,
  &robot_hardware__msg__EarielYawPitch__get_type_hash,
  &robot_hardware__msg__EarielYawPitch__get_type_description,
  &robot_hardware__msg__EarielYawPitch__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace robot_hardware


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<robot_hardware::msg::EarielYawPitch>()
{
  return &::robot_hardware::msg::rosidl_typesupport_introspection_cpp::EarielYawPitch_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, robot_hardware, msg, EarielYawPitch)() {
  return &::robot_hardware::msg::rosidl_typesupport_introspection_cpp::EarielYawPitch_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
