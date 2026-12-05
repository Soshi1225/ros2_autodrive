// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/oberon_encoders.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/OberonEncoders in the package robot_hardware.
typedef struct robot_hardware__msg__OberonEncoders
{
  int32_t enc1;
  int32_t enc2;
} robot_hardware__msg__OberonEncoders;

// Struct for a sequence of robot_hardware__msg__OberonEncoders.
typedef struct robot_hardware__msg__OberonEncoders__Sequence
{
  robot_hardware__msg__OberonEncoders * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__OberonEncoders__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__OBERON_ENCODERS__STRUCT_H_
