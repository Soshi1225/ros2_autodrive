// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/EarielPosition.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/eariel_position__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__EarielPosition__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x6c, 0x75, 0x19, 0xbd, 0xae, 0x99, 0x6d, 0x3c,
      0xa7, 0xa1, 0x83, 0x53, 0xd3, 0x92, 0x76, 0x94,
      0xcc, 0xae, 0x61, 0x16, 0xf1, 0xb7, 0xcd, 0x63,
      0xf8, 0xeb, 0xa5, 0x65, 0x32, 0x64, 0xdd, 0xca,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__EarielPosition__TYPE_NAME[] = "robot_hardware/msg/EarielPosition";

// Define type names, field names, and default values
static char robot_hardware__msg__EarielPosition__FIELD_NAME__x[] = "x";
static char robot_hardware__msg__EarielPosition__FIELD_NAME__y[] = "y";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__EarielPosition__FIELDS[] = {
  {
    {robot_hardware__msg__EarielPosition__FIELD_NAME__x, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__EarielPosition__FIELD_NAME__y, 1, 1},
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
robot_hardware__msg__EarielPosition__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__EarielPosition__TYPE_NAME, 33, 33},
      {robot_hardware__msg__EarielPosition__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# Raw counts from CAN ID 0x103.\n"
  "int32 x\n"
  "int32 y";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__EarielPosition__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__EarielPosition__TYPE_NAME, 33, 33},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 48, 48},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__EarielPosition__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__EarielPosition__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
