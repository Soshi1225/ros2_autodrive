// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice
#include "robot_hardware/msg/detail/oberon_encoders__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
robot_hardware__msg__OberonEncoders__init(robot_hardware__msg__OberonEncoders * msg)
{
  if (!msg) {
    return false;
  }
  // enc1
  // enc2
  return true;
}

void
robot_hardware__msg__OberonEncoders__fini(robot_hardware__msg__OberonEncoders * msg)
{
  if (!msg) {
    return;
  }
  // enc1
  // enc2
}

bool
robot_hardware__msg__OberonEncoders__are_equal(const robot_hardware__msg__OberonEncoders * lhs, const robot_hardware__msg__OberonEncoders * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // enc1
  if (lhs->enc1 != rhs->enc1) {
    return false;
  }
  // enc2
  if (lhs->enc2 != rhs->enc2) {
    return false;
  }
  return true;
}

bool
robot_hardware__msg__OberonEncoders__copy(
  const robot_hardware__msg__OberonEncoders * input,
  robot_hardware__msg__OberonEncoders * output)
{
  if (!input || !output) {
    return false;
  }
  // enc1
  output->enc1 = input->enc1;
  // enc2
  output->enc2 = input->enc2;
  return true;
}

robot_hardware__msg__OberonEncoders *
robot_hardware__msg__OberonEncoders__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_hardware__msg__OberonEncoders * msg = (robot_hardware__msg__OberonEncoders *)allocator.allocate(sizeof(robot_hardware__msg__OberonEncoders), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(robot_hardware__msg__OberonEncoders));
  bool success = robot_hardware__msg__OberonEncoders__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
robot_hardware__msg__OberonEncoders__destroy(robot_hardware__msg__OberonEncoders * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    robot_hardware__msg__OberonEncoders__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
robot_hardware__msg__OberonEncoders__Sequence__init(robot_hardware__msg__OberonEncoders__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_hardware__msg__OberonEncoders * data = NULL;

  if (size) {
    data = (robot_hardware__msg__OberonEncoders *)allocator.zero_allocate(size, sizeof(robot_hardware__msg__OberonEncoders), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = robot_hardware__msg__OberonEncoders__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        robot_hardware__msg__OberonEncoders__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
robot_hardware__msg__OberonEncoders__Sequence__fini(robot_hardware__msg__OberonEncoders__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      robot_hardware__msg__OberonEncoders__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

robot_hardware__msg__OberonEncoders__Sequence *
robot_hardware__msg__OberonEncoders__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_hardware__msg__OberonEncoders__Sequence * array = (robot_hardware__msg__OberonEncoders__Sequence *)allocator.allocate(sizeof(robot_hardware__msg__OberonEncoders__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = robot_hardware__msg__OberonEncoders__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
robot_hardware__msg__OberonEncoders__Sequence__destroy(robot_hardware__msg__OberonEncoders__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    robot_hardware__msg__OberonEncoders__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
robot_hardware__msg__OberonEncoders__Sequence__are_equal(const robot_hardware__msg__OberonEncoders__Sequence * lhs, const robot_hardware__msg__OberonEncoders__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!robot_hardware__msg__OberonEncoders__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
robot_hardware__msg__OberonEncoders__Sequence__copy(
  const robot_hardware__msg__OberonEncoders__Sequence * input,
  robot_hardware__msg__OberonEncoders__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(robot_hardware__msg__OberonEncoders);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    robot_hardware__msg__OberonEncoders * data =
      (robot_hardware__msg__OberonEncoders *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!robot_hardware__msg__OberonEncoders__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          robot_hardware__msg__OberonEncoders__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!robot_hardware__msg__OberonEncoders__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
