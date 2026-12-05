// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from robot_hardware:msg/CanFrame.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "robot_hardware/msg/detail/can_frame__rosidl_typesupport_introspection_c.h"
#include "robot_hardware/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "robot_hardware/msg/detail/can_frame__functions.h"
#include "robot_hardware/msg/detail/can_frame__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  robot_hardware__msg__CanFrame__init(message_memory);
}

void robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_fini_function(void * message_memory)
{
  robot_hardware__msg__CanFrame__fini(message_memory);
}

size_t robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__size_function__CanFrame__data(
  const void * untyped_member)
{
  (void)untyped_member;
  return 8;
}

const void * robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__get_const_function__CanFrame__data(
  const void * untyped_member, size_t index)
{
  const uint8_t * member =
    (const uint8_t *)(untyped_member);
  return &member[index];
}

void * robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__get_function__CanFrame__data(
  void * untyped_member, size_t index)
{
  uint8_t * member =
    (uint8_t *)(untyped_member);
  return &member[index];
}

void robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__fetch_function__CanFrame__data(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const uint8_t * item =
    ((const uint8_t *)
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__get_const_function__CanFrame__data(untyped_member, index));
  uint8_t * value =
    (uint8_t *)(untyped_value);
  *value = *item;
}

void robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__assign_function__CanFrame__data(
  void * untyped_member, size_t index, const void * untyped_value)
{
  uint8_t * item =
    ((uint8_t *)
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__get_function__CanFrame__data(untyped_member, index));
  const uint8_t * value =
    (const uint8_t *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_member_array[5] = {
  {
    "id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware__msg__CanFrame, id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_extended",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware__msg__CanFrame, is_extended),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_rtr",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware__msg__CanFrame, is_rtr),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "dlc",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_hardware__msg__CanFrame, dlc),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "data",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    8,  // array size
    false,  // is upper bound
    offsetof(robot_hardware__msg__CanFrame, data),  // bytes offset in struct
    NULL,  // default value
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__size_function__CanFrame__data,  // size() function pointer
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__get_const_function__CanFrame__data,  // get_const(index) function pointer
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__get_function__CanFrame__data,  // get(index) function pointer
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__fetch_function__CanFrame__data,  // fetch(index, &value) function pointer
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__assign_function__CanFrame__data,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_members = {
  "robot_hardware__msg",  // message namespace
  "CanFrame",  // message name
  5,  // number of fields
  sizeof(robot_hardware__msg__CanFrame),
  false,  // has_any_key_member_
  robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_member_array,  // message members
  robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_init_function,  // function to initialize message memory (memory has to be allocated)
  robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_type_support_handle = {
  0,
  &robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_members,
  get_message_typesupport_handle_function,
  &robot_hardware__msg__CanFrame__get_type_hash,
  &robot_hardware__msg__CanFrame__get_type_description,
  &robot_hardware__msg__CanFrame__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_robot_hardware
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, robot_hardware, msg, CanFrame)() {
  if (!robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_type_support_handle.typesupport_identifier) {
    robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &robot_hardware__msg__CanFrame__rosidl_typesupport_introspection_c__CanFrame_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
