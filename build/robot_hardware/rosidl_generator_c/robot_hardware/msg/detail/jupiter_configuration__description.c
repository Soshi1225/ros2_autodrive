// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/JupiterConfiguration.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/jupiter_configuration__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__JupiterConfiguration__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xa4, 0x2b, 0x49, 0xc3, 0xe3, 0x56, 0xd6, 0xba,
      0x9c, 0xe2, 0x1f, 0x21, 0x13, 0x79, 0x34, 0x3b,
      0x9c, 0x8f, 0xf9, 0x89, 0xae, 0xfe, 0x90, 0xd3,
      0x1a, 0x02, 0x10, 0xf5, 0xaf, 0x1f, 0xc6, 0x2e,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__JupiterConfiguration__TYPE_NAME[] = "robot_hardware/msg/JupiterConfiguration";

// Define type names, field names, and default values
static char robot_hardware__msg__JupiterConfiguration__FIELD_NAME__motor_id[] = "motor_id";
static char robot_hardware__msg__JupiterConfiguration__FIELD_NAME__operation[] = "operation";
static char robot_hardware__msg__JupiterConfiguration__FIELD_NAME__kp[] = "kp";
static char robot_hardware__msg__JupiterConfiguration__FIELD_NAME__ki[] = "ki";
static char robot_hardware__msg__JupiterConfiguration__FIELD_NAME__kd[] = "kd";
static char robot_hardware__msg__JupiterConfiguration__FIELD_NAME__motor_type[] = "motor_type";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__JupiterConfiguration__FIELDS[] = {
  {
    {robot_hardware__msg__JupiterConfiguration__FIELD_NAME__motor_id, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterConfiguration__FIELD_NAME__operation, 9, 9},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterConfiguration__FIELD_NAME__kp, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterConfiguration__FIELD_NAME__ki, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterConfiguration__FIELD_NAME__kd, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterConfiguration__FIELD_NAME__motor_type, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
robot_hardware__msg__JupiterConfiguration__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__JupiterConfiguration__TYPE_NAME, 39, 39},
      {robot_hardware__msg__JupiterConfiguration__FIELDS, 6, 6},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "uint8 RPM_PID=0\n"
  "uint8 POSITION_PID=1\n"
  "uint8 RESET_POSITION=2\n"
  "uint8 MOTOR_TYPE=3\n"
  "uint8 motor_id\n"
  "uint8 operation\n"
  "# Signed fixed-point gains (gain multiplied by 1000).\n"
  "int16 kp\n"
  "int16 ki\n"
  "int16 kd\n"
  "# 0 for M2006, 1 for M3508.\n"
  "uint8 motor_type";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__JupiterConfiguration__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__JupiterConfiguration__TYPE_NAME, 39, 39},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 236, 236},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__JupiterConfiguration__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__JupiterConfiguration__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
