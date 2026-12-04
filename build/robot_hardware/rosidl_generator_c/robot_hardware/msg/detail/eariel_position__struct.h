// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/EarielPosition.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/eariel_position.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/EarielPosition in the package robot_hardware.
/**
  * Raw counts from CAN ID 0x103.
 */
typedef struct robot_hardware__msg__EarielPosition
{
  int32_t x;
  int32_t y;
} robot_hardware__msg__EarielPosition;

// Struct for a sequence of robot_hardware__msg__EarielPosition.
typedef struct robot_hardware__msg__EarielPosition__Sequence
{
  robot_hardware__msg__EarielPosition * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__EarielPosition__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__EARIEL_POSITION__STRUCT_H_
