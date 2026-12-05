// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/EarielYawPitch.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/eariel_yaw_pitch__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__EarielYawPitch__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xac, 0xd2, 0xd7, 0x72, 0x67, 0x93, 0x39, 0x5c,
      0x70, 0xb7, 0x27, 0x75, 0x94, 0xb1, 0x27, 0x59,
      0x10, 0x66, 0x33, 0x04, 0x9f, 0x6e, 0xc7, 0x49,
      0x40, 0x50, 0xcc, 0xcd, 0xdb, 0x86, 0x9e, 0xac,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__EarielYawPitch__TYPE_NAME[] = "robot_hardware/msg/EarielYawPitch";

// Define type names, field names, and default values
static char robot_hardware__msg__EarielYawPitch__FIELD_NAME__yaw[] = "yaw";
static char robot_hardware__msg__EarielYawPitch__FIELD_NAME__pitch[] = "pitch";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__EarielYawPitch__FIELDS[] = {
  {
    {robot_hardware__msg__EarielYawPitch__FIELD_NAME__yaw, 3, 3},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__EarielYawPitch__FIELD_NAME__pitch, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
robot_hardware__msg__EarielYawPitch__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__EarielYawPitch__TYPE_NAME, 33, 33},
      {robot_hardware__msg__EarielYawPitch__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# Raw firmware angular units from CAN ID 0x104.\n"
  "float32 yaw\n"
  "float32 pitch";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__EarielYawPitch__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__EarielYawPitch__TYPE_NAME, 33, 33},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 74, 74},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__EarielYawPitch__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__EarielYawPitch__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
