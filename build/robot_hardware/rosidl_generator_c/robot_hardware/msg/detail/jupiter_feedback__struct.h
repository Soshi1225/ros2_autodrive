// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_feedback.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/JupiterFeedback in the package robot_hardware.
typedef struct robot_hardware__msg__JupiterFeedback
{
  uint8_t motor_id;
  int16_t current;
  int16_t rpm;
  int32_t position;
} robot_hardware__msg__JupiterFeedback;

// Struct for a sequence of robot_hardware__msg__JupiterFeedback.
typedef struct robot_hardware__msg__JupiterFeedback__Sequence
{
  robot_hardware__msg__JupiterFeedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__JupiterFeedback__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__STRUCT_H_
