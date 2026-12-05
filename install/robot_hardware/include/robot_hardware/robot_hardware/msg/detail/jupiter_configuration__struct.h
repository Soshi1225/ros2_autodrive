// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_hardware:msg/JupiterConfiguration.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_configuration.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__STRUCT_H_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Constant 'RPM_PID'.
enum
{
  robot_hardware__msg__JupiterConfiguration__RPM_PID = 0
};

/// Constant 'POSITION_PID'.
enum
{
  robot_hardware__msg__JupiterConfiguration__POSITION_PID = 1
};

/// Constant 'RESET_POSITION'.
enum
{
  robot_hardware__msg__JupiterConfiguration__RESET_POSITION = 2
};

/// Constant 'MOTOR_TYPE'.
enum
{
  robot_hardware__msg__JupiterConfiguration__MOTOR_TYPE = 3
};

/// Struct defined in msg/JupiterConfiguration in the package robot_hardware.
typedef struct robot_hardware__msg__JupiterConfiguration
{
  uint8_t motor_id;
  uint8_t operation;
  /// Signed fixed-point gains (gain multiplied by 1000).
  int16_t kp;
  int16_t ki;
  int16_t kd;
  /// 0 for M2006, 1 for M3508.
  uint8_t motor_type;
} robot_hardware__msg__JupiterConfiguration;

// Struct for a sequence of robot_hardware__msg__JupiterConfiguration.
typedef struct robot_hardware__msg__JupiterConfiguration__Sequence
{
  robot_hardware__msg__JupiterConfiguration * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_hardware__msg__JupiterConfiguration__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_CONFIGURATION__STRUCT_H_
