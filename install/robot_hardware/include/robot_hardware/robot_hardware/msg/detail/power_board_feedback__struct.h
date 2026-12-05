// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/PowerBoardFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/power_board_feedback.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/PowerBoardFeedback in the package robot_hardware.
typedef struct robot_hardware__msg__PowerBoardFeedback
{
  uint8_t power_status;
  uint32_t milli_ampere;
} robot_hardware__msg__PowerBoardFeedback;

// Struct for a sequence of robot_hardware__msg__PowerBoardFeedback.
typedef struct robot_hardware__msg__PowerBoardFeedback__Sequence
{
  robot_hardware__msg__PowerBoardFeedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__PowerBoardFeedback__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__POWER_BOARD_FEEDBACK__STRUCT_H_
