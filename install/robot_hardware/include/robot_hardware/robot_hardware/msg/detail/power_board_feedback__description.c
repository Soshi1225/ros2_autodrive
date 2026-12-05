// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/PowerBoardFeedback.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/power_board_feedback__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__PowerBoardFeedback__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x68, 0xf6, 0xac, 0xa1, 0xa5, 0xd4, 0x10, 0x51,
      0xde, 0xec, 0xa3, 0x1d, 0xfd, 0x3f, 0x77, 0x54,
      0xb7, 0x0e, 0xba, 0x85, 0x10, 0x8c, 0xfa, 0xfb,
      0x8b, 0x2a, 0xbc, 0x9a, 0x75, 0x66, 0x5b, 0x2e,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__PowerBoardFeedback__TYPE_NAME[] = "robot_hardware/msg/PowerBoardFeedback";

// Define type names, field names, and default values
static char robot_hardware__msg__PowerBoardFeedback__FIELD_NAME__power_status[] = "power_status";
static char robot_hardware__msg__PowerBoardFeedback__FIELD_NAME__milli_ampere[] = "milli_ampere";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__PowerBoardFeedback__FIELDS[] = {
  {
    {robot_hardware__msg__PowerBoardFeedback__FIELD_NAME__power_status, 12, 12},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__PowerBoardFeedback__FIELD_NAME__milli_ampere, 12, 12},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
robot_hardware__msg__PowerBoardFeedback__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__PowerBoardFeedback__TYPE_NAME, 37, 37},
      {robot_hardware__msg__PowerBoardFeedback__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "uint8 power_status\n"
  "uint32 milli_ampere";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__PowerBoardFeedback__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__PowerBoardFeedback__TYPE_NAME, 37, 37},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 39, 39},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__PowerBoardFeedback__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__PowerBoardFeedback__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
