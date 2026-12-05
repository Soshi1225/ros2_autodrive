// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_hardware:msg/CanFrame.idl
// generated code does not contain a copyright notice

#include "robot_hardware/msg/detail/can_frame__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__CanFrame__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x08, 0x46, 0xdb, 0xfa, 0xbe, 0x1c, 0x9e, 0x73,
      0x69, 0x2e, 0x42, 0x58, 0x0d, 0xfa, 0xb9, 0x55,
      0x76, 0x08, 0x91, 0x91, 0x66, 0xf2, 0x61, 0x20,
      0xc0, 0x3d, 0xca, 0x94, 0x8b, 0x34, 0xcb, 0x48,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_hardware__msg__CanFrame__TYPE_NAME[] = "robot_hardware/msg/CanFrame";

// Define type names, field names, and default values
static char robot_hardware__msg__CanFrame__FIELD_NAME__id[] = "id";
static char robot_hardware__msg__CanFrame__FIELD_NAME__is_extended[] = "is_extended";
static char robot_hardware__msg__CanFrame__FIELD_NAME__is_rtr[] = "is_rtr";
static char robot_hardware__msg__CanFrame__FIELD_NAME__dlc[] = "dlc";
static char robot_hardware__msg__CanFrame__FIELD_NAME__data[] = "data";

static rosidl_runtime_c__type_description__Field robot_hardware__msg__CanFrame__FIELDS[] = {
  {
    {robot_hardware__msg__CanFrame__FIELD_NAME__id, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__CanFrame__FIELD_NAME__is_extended, 11, 11},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__CanFrame__FIELD_NAME__is_rtr, 6, 6},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__CanFrame__FIELD_NAME__dlc, 3, 3},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_hardware__msg__CanFrame__FIELD_NAME__data, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8_ARRAY,
      8,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
robot_hardware__msg__CanFrame__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_hardware__msg__CanFrame__TYPE_NAME, 27, 27},
      {robot_hardware__msg__CanFrame__FIELDS, 5, 5},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# Classic CAN arbitration identifier (11-bit standard or 29-bit extended).\n"
  "uint32 id\n"
  "bool is_extended\n"
  "bool is_rtr\n"
  "# Payload length for a data frame, requested length for a remote frame.\n"
  "uint8 dlc\n"
  "# Only the first dlc bytes are used. Remote frames carry no payload.\n"
  "uint8[8] data";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__CanFrame__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_hardware__msg__CanFrame__TYPE_NAME, 27, 27},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 279, 279},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__CanFrame__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_hardware__msg__CanFrame__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
