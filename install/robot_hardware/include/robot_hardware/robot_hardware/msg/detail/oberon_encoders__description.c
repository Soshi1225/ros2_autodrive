// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/oberon_encoders__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__OberonEncoders__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x86, 0xde, 0x24, 0xb0, 0x14, 0xf4, 0x71, 0xb5,
      0x7f, 0x5a, 0xfc, 0xac, 0xd3, 0x19, 0x03, 0xbc,
      0x84, 0x40, 0xff, 0x9c, 0xe8, 0xbf, 0xc5, 0xc5,
      0xc3, 0xa1, 0xb5, 0x03, 0x7b, 0x7d, 0xcc, 0xbd,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__OberonEncoders__TYPE_NAME[] = "robot_hardware/msg/OberonEncoders";

// Define type names, field names, and default values
static char robot_hardware__msg__OberonEncoders__FIELD_NAME__enc1[] = "enc1";
static char robot_hardware__msg__OberonEncoders__FIELD_NAME__enc2[] = "enc2";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__OberonEncoders__FIELDS[] = {
  {
    {robot_hardware__msg__OberonEncoders__FIELD_NAME__enc1, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__OberonEncoders__FIELD_NAME__enc2, 4, 4},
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
robot_hardware__msg__OberonEncoders__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__OberonEncoders__TYPE_NAME, 33, 33},
      {robot_hardware__msg__OberonEncoders__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "int32 enc1\n"
  "int32 enc2";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__OberonEncoders__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__OberonEncoders__TYPE_NAME, 33, 33},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 22, 22},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__OberonEncoders__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__OberonEncoders__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
