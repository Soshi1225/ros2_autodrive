// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/EarielYawPitch.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/eariel_yaw_pitch.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/EarielYawPitch in the package robot_hardware.
/**
  * Raw firmware angular units from CAN ID 0x104.
 */
typedef struct robot_hardware__msg__EarielYawPitch
{
  float yaw;
  float pitch;
} robot_hardware__msg__EarielYawPitch;

// Struct for a sequence of robot_hardware__msg__EarielYawPitch.
typedef struct robot_hardware__msg__EarielYawPitch__Sequence
{
  robot_hardware__msg__EarielYawPitch * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__EarielYawPitch__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__EARIEL_YAW_PITCH__STRUCT_H_
