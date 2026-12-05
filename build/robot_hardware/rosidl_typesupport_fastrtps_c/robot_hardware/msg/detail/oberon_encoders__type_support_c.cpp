// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice
#include "robot_hardware/msg/detail/oberon_encoders__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <cstddef>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/serialization_helpers.hpp"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "robot_hardware/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "robot_hardware/msg/detail/oberon_encoders__struct.h"
#include "robot_hardware/msg/detail/oberon_encoders__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif


// forward declare type support functions


using _OberonEncoders__ros_msg_type = robot_hardware__msg__OberonEncoders;


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
bool cdr_serialize_robot_hardware__msg__OberonEncoders(
  const robot_hardware__msg__OberonEncoders * ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Field name: enc1
  {
    cdr << ros_message->enc1;
  }

  // Field name: enc2
  {
    cdr << ros_message->enc2;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
bool cdr_deserialize_robot_hardware__msg__OberonEncoders(
  eprosima::fastcdr::Cdr & cdr,
  robot_hardware__msg__OberonEncoders * ros_message)
{
  // Field name: enc1
  {
    cdr >> ros_message->enc1;
  }

  // Field name: enc2
  {
    cdr >> ros_message->enc2;
  }

  return true;
}  // NOLINT(readability/fn_size)


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t get_serialized_size_robot_hardware__msg__OberonEncoders(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _OberonEncoders__ros_msg_type * ros_message = static_cast<const _OberonEncoders__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Field name: enc1
  {
    size_t item_size = sizeof(ros_message->enc1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: enc2
  {
    size_t item_size = sizeof(ros_message->enc2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}


ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t max_serialized_size_robot_hardware__msg__OberonEncoders(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // Field name: enc1
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: enc2
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }


  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = robot_hardware__msg__OberonEncoders;
    is_plain =
      (
      offsetof(DataType, enc2) +
      last_member_size
      ) == ret_val;
  }
  return ret_val;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
bool cdr_serialize_key_robot_hardware__msg__OberonEncoders(
  const robot_hardware__msg__OberonEncoders * ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Field name: enc1
  {
    cdr << ros_message->enc1;
  }

  // Field name: enc2
  {
    cdr << ros_message->enc2;
  }

  return true;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t get_serialized_size_key_robot_hardware__msg__OberonEncoders(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _OberonEncoders__ros_msg_type * ros_message = static_cast<const _OberonEncoders__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;

  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Field name: enc1
  {
    size_t item_size = sizeof(ros_message->enc1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  // Field name: enc2
  {
    size_t item_size = sizeof(ros_message->enc2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_robot_hardware
size_t max_serialized_size_key_robot_hardware__msg__OberonEncoders(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;
  // Field name: enc1
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Field name: enc2
  {
    size_t array_size = 1;
    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = robot_hardware__msg__OberonEncoders;
    is_plain =
      (
      offsetof(DataType, enc2) +
      last_member_size
      ) == ret_val;
  }
  return ret_val;
}


static bool _OberonEncoders__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const robot_hardware__msg__OberonEncoders * ros_message = static_cast<const robot_hardware__msg__OberonEncoders *>(untyped_ros_message);
  (void)ros_message;
  return cdr_serialize_robot_hardware__msg__OberonEncoders(ros_message, cdr);
}

static bool _OberonEncoders__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  robot_hardware__msg__OberonEncoders * ros_message = static_cast<robot_hardware__msg__OberonEncoders *>(untyped_ros_message);
  (void)ros_message;
  return cdr_deserialize_robot_hardware__msg__OberonEncoders(cdr, ros_message);
}

static uint32_t _OberonEncoders__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_robot_hardware__msg__OberonEncoders(
      untyped_ros_message, 0));
}

static size_t _OberonEncoders__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_robot_hardware__msg__OberonEncoders(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_OberonEncoders = {
  "robot_hardware::msg",
  "OberonEncoders",
  _OberonEncoders__cdr_serialize,
  _OberonEncoders__cdr_deserialize,
  _OberonEncoders__get_serialized_size,
  _OberonEncoders__max_serialized_size,
  nullptr
};

static rosidl_message_type_support_t _OberonEncoders__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_OberonEncoders,
  get_message_typesupport_handle_function,
  &robot_hardware__msg__OberonEncoders__get_type_hash,
  &robot_hardware__msg__OberonEncoders__get_type_description,
  &robot_hardware__msg__OberonEncoders__get_type_description_sources,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, robot_hardware, msg, OberonEncoders)() {
  return &_OberonEncoders__type_support;
}

#if defined(__cplusplus)
}
#endif
