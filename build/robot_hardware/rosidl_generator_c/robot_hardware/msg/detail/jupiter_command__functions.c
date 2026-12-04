// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from robot_hardware:msg/JupiterCommand.idl
// generated code does not contain a copyright notice
#include "robot_hardware/msg/detail/jupiter_command__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
robot_hardware__msg__JupiterCommand__init(robot_hardware__msg__JupiterCommand * msg)
{
  if (!msg) {
    return false;
  }
  // motor_id
  // target_current
  // target_rpm
  // target_position
  // mode
  return true;
}

void
robot_hardware__msg__JupiterCommand__fini(robot_hardware__msg__JupiterCommand * msg)
{
  if (!msg) {
    return;
  }
  // motor_id
  // target_current
  // target_rpm
  // target_position
  // mode
}

bool
robot_hardware__msg__JupiterCommand__are_equal(const robot_hardware__msg__JupiterCommand * lhs, const robot_hardware__msg__JupiterCommand * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // motor_id
  if (lhs->motor_id != rhs->motor_id) {
    return false;
  }
  // target_current
  if (lhs->target_current != rhs->target_current) {
    return false;
  }
  // target_rpm
  if (lhs->target_rpm != rhs->target_rpm) {
    return false;
  }
  // target_position
  if (lhs->target_position != rhs->target_position) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  return true;
}

bool
robot_hardware__msg__JupiterCommand__copy(
  const robot_hardware__msg__JupiterCommand * input,
  robot_hardware__msg__JupiterCommand * output)
{
  if (!input || !output) {
    return false;
  }
  // motor_id
  output->motor_id = input->motor_id;
  // target_current
  output->target_current = input->target_current;
  // target_rpm
  output->target_rpm = input->target_rpm;
  // target_position
  output->target_position = input->target_position;
  // mode
  output->mode = input->mode;
  return true;
}

robot_hardware__msg__JupiterCommand *
robot_hardware__msg__JupiterCommand__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_hardware__msg__JupiterCommand * msg = (robot_hardware__msg__JupiterCommand *)allocator.allocate(sizeof(robot_hardware__msg__JupiterCommand), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(robot_hardware__msg__JupiterCommand));
  bool success = robot_hardware__msg__JupiterCommand__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
robot_hardware__msg__JupiterCommand__destroy(robot_hardware__msg__JupiterCommand * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    robot_hardware__msg__JupiterCommand__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
robot_hardware__msg__JupiterCommand__Sequence__init(robot_hardware__msg__JupiterCommand__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_hardware__msg__JupiterCommand * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(robot_hardware__msg__JupiterCommand)) {
      return false;
    }
    data = (robot_hardware__msg__JupiterCommand *)allocator.zero_allocate(size, sizeof(robot_hardware__msg__JupiterCommand), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = robot_hardware__msg__JupiterCommand__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        robot_hardware__msg__JupiterCommand__fini(&data[i - 1]);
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
robot_hardware__msg__JupiterCommand__Sequence__fini(robot_hardware__msg__JupiterCommand__Sequence * array)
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
      robot_hardware__msg__JupiterCommand__fini(&array->data[i]);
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

robot_hardware__msg__JupiterCommand__Sequence *
robot_hardware__msg__JupiterCommand__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_hardware__msg__JupiterCommand__Sequence * array = (robot_hardware__msg__JupiterCommand__Sequence *)allocator.allocate(sizeof(robot_hardware__msg__JupiterCommand__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = robot_hardware__msg__JupiterCommand__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
robot_hardware__msg__JupiterCommand__Sequence__destroy(robot_hardware__msg__JupiterCommand__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    robot_hardware__msg__JupiterCommand__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
robot_hardware__msg__JupiterCommand__Sequence__are_equal(const robot_hardware__msg__JupiterCommand__Sequence * lhs, const robot_hardware__msg__JupiterCommand__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!robot_hardware__msg__JupiterCommand__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
robot_hardware__msg__JupiterCommand__Sequence__copy(
  const robot_hardware__msg__JupiterCommand__Sequence * input,
  robot_hardware__msg__JupiterCommand__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(robot_hardware__msg__JupiterCommand)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(robot_hardware__msg__JupiterCommand);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    robot_hardware__msg__JupiterCommand * data =
      (robot_hardware__msg__JupiterCommand *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!robot_hardware__msg__JupiterCommand__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          robot_hardware__msg__JupiterCommand__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!robot_hardware__msg__JupiterCommand__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
