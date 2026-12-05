// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/JupiterCommand.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/jupiter_command__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__JupiterCommand__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x05, 0xf0, 0xed, 0x46, 0xb0, 0x38, 0xcf, 0xac,
      0xc8, 0xa2, 0xa1, 0xf3, 0x9c, 0x37, 0x94, 0x49,
      0x6e, 0x00, 0xc4, 0x44, 0x49, 0x32, 0x13, 0x26,
      0x48, 0x18, 0xe7, 0xa2, 0xfb, 0x60, 0xa3, 0xe4,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__JupiterCommand__TYPE_NAME[] = "robot_hardware/msg/JupiterCommand";

// Define type names, field names, and default values
static char robot_hardware__msg__JupiterCommand__FIELD_NAME__motor_id[] = "motor_id";
static char robot_hardware__msg__JupiterCommand__FIELD_NAME__target_current[] = "target_current";
static char robot_hardware__msg__JupiterCommand__FIELD_NAME__target_rpm[] = "target_rpm";
static char robot_hardware__msg__JupiterCommand__FIELD_NAME__target_position[] = "target_position";
static char robot_hardware__msg__JupiterCommand__FIELD_NAME__mode[] = "mode";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__JupiterCommand__FIELDS[] = {
  {
    {robot_hardware__msg__JupiterCommand__FIELD_NAME__motor_id, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterCommand__FIELD_NAME__target_current, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterCommand__FIELD_NAME__target_rpm, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterCommand__FIELD_NAME__target_position, 15, 15},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterCommand__FIELD_NAME__mode, 4, 4},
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
robot_hardware__msg__JupiterCommand__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__JupiterCommand__TYPE_NAME, 33, 33},
      {robot_hardware__msg__JupiterCommand__FIELDS, 5, 5},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "uint8 motor_id\n"
  "int16 target_current\n"
  "int16 target_rpm\n"
  "int32 target_position\n"
  "# Firmware mode, 0 through 3.\n"
  "uint8 mode";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__JupiterCommand__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__JupiterCommand__TYPE_NAME, 33, 33},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 116, 116},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__JupiterCommand__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__JupiterCommand__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
