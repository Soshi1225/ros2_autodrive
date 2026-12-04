// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/jupiter_feedback__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__JupiterFeedback__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x6b, 0x63, 0xec, 0x37, 0x07, 0xd9, 0x2b, 0x13,
      0x23, 0x48, 0x22, 0xa8, 0xff, 0xe3, 0x7c, 0x9b,
      0x82, 0x5b, 0x29, 0x32, 0x59, 0xfb, 0x6b, 0xf0,
      0xf5, 0x40, 0xfd, 0x5a, 0x3b, 0xb1, 0xd5, 0x5e,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__JupiterFeedback__TYPE_NAME[] = "robot_hardware/msg/JupiterFeedback";

// Define type names, field names, and default values
static char robot_hardware__msg__JupiterFeedback__FIELD_NAME__motor_id[] = "motor_id";
static char robot_hardware__msg__JupiterFeedback__FIELD_NAME__current[] = "current";
static char robot_hardware__msg__JupiterFeedback__FIELD_NAME__rpm[] = "rpm";
static char robot_hardware__msg__JupiterFeedback__FIELD_NAME__position[] = "position";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__JupiterFeedback__FIELDS[] = {
  {
    {robot_hardware__msg__JupiterFeedback__FIELD_NAME__motor_id, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterFeedback__FIELD_NAME__current, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterFeedback__FIELD_NAME__rpm, 3, 3},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__JupiterFeedback__FIELD_NAME__position, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
robot_hardware__msg__JupiterFeedback__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__JupiterFeedback__TYPE_NAME, 34, 34},
      {robot_hardware__msg__JupiterFeedback__FIELDS, 4, 4},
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
  "int16 current\n"
  "int16 rpm\n"
  "int32 position";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__JupiterFeedback__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__JupiterFeedback__TYPE_NAME, 34, 34},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 54, 54},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__JupiterFeedback__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__JupiterFeedback__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
