// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/CanFrame.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/can_frame.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__CAN_FRAME__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__CAN_FRAME__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/CanFrame in the package robot_hardware.
/**
  * Classic CAN arbitration identifier (11-bit standard or 29-bit extended).
 */
typedef struct robot_hardware__msg__CanFrame
{
  uint32_t id;
  bool is_extended;
  bool is_rtr;
  /// Payload length for a data frame, requested length for a remote frame.
  uint8_t dlc;
  /// Only the first dlc bytes are used. Remote frames carry no payload.
  uint8_t data[8];
} robot_hardware__msg__CanFrame;

// Struct for a sequence of robot_hardware__msg__CanFrame.
typedef struct robot_hardware__msg__CanFrame__Sequence
{
  robot_hardware__msg__CanFrame * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__CanFrame__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__CAN_FRAME__STRUCT_H_
