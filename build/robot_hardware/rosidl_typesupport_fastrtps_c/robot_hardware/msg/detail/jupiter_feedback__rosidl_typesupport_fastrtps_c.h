// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice
#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "robot_hardware/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "robot_hardware/msg/detail/jupiter_feedback__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
bool cdr_serialize_robot_hardware__msg__JupiterFeedback(
  const robot_hardware__msg__JupiterFeedback * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
bool cdr_deserialize_robot_hardware__msg__JupiterFeedback(
  eprosima::fastcdr::Cdr &,
  robot_hardware__msg__JupiterFeedback * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t get_serialized_size_robot_hardware__msg__JupiterFeedback(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t max_serialized_size_robot_hardware__msg__JupiterFeedback(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
bool cdr_serialize_key_robot_hardware__msg__JupiterFeedback(
  const robot_hardware__msg__JupiterFeedback * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t get_serialized_size_key_robot_hardware__msg__JupiterFeedback(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t max_serialized_size_key_robot_hardware__msg__JupiterFeedback(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, robot_hardware, msg, JupiterFeedback)();

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
