// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/JupiterCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_command.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/JupiterCommand in the package robot_hardware.
typedef struct robot_hardware__msg__JupiterCommand
{
  uint8_t motor_id;
  int16_t target_current;
  int16_t target_rpm;
  int32_t target_position;
  /// Firmware mode, 0 through 3.
  uint8_t mode;
} robot_hardware__msg__JupiterCommand;

// Struct for a sequence of robot_hardware__msg__JupiterCommand.
typedef struct robot_hardware__msg__JupiterCommand__Sequence
{
  robot_hardware__msg__JupiterCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__JupiterCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_COMMAND__STRUCT_H_
