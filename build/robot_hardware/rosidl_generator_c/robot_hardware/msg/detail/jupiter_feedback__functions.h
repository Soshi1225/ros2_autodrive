// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from robot_hardware:msg/JupiterFeedback.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_hardware/msg/jupiter_feedback.h"


#ifndef ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__FUNCTIONS_H_
#define ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/action_type_support_struct.h"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_runtime_c/service_type_support_struct.h"
#include "rosidl_runtime_c/type_description/type_description__struct.h"
#include "rosidl_runtime_c/type_description/type_source__struct.h"
#include "rosidl_runtime_c/type_hash.h"
#include "rosidl_runtime_c/visibility_control.h"
#include "robot_hardware/msg/rosidl_generator_c__visibility_control.h"

#include "robot_hardware/msg/detail/jupiter_feedback__struct.h"

/// Initialize msg/JupiterFeedback message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * robot_hardware__msg__JupiterFeedback
 * )) before or use
 * robot_hardware__msg__JupiterFeedback__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
bool
robot_hardware__msg__JupiterFeedback__init(robot_hardware__msg__JupiterFeedback * msg);

/// Finalize msg/JupiterFeedback message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
void
robot_hardware__msg__JupiterFeedback__fini(robot_hardware__msg__JupiterFeedback * msg);

/// Create msg/JupiterFeedback message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * robot_hardware__msg__JupiterFeedback__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
robot_hardware__msg__JupiterFeedback *
robot_hardware__msg__JupiterFeedback__create(void);

/// Destroy msg/JupiterFeedback message.
/**
 * It calls
 * robot_hardware__msg__JupiterFeedback__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
void
robot_hardware__msg__JupiterFeedback__destroy(robot_hardware__msg__JupiterFeedback * msg);

/// Check for msg/JupiterFeedback message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
bool
robot_hardware__msg__JupiterFeedback__are_equal(const robot_hardware__msg__JupiterFeedback * lhs, const robot_hardware__msg__JupiterFeedback * rhs);

/// Copy a msg/JupiterFeedback message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
bool
robot_hardware__msg__JupiterFeedback__copy(
  const robot_hardware__msg__JupiterFeedback * input,
  robot_hardware__msg__JupiterFeedback * output);

/// Retrieve pointer to the hash of the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_type_hash_t *
robot_hardware__msg__JupiterFeedback__get_type_hash(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_runtime_c__type_description__TypeDescription *
robot_hardware__msg__JupiterFeedback__get_type_description(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_runtime_c__type_description__TypeSource *
robot_hardware__msg__JupiterFeedback__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_hardware__msg__JupiterFeedback__get_type_description_sources(
  const rosidl_message_type_support_t * type_support);

/// Initialize array of msg/JupiterFeedback messages.
/**
 * It allocates the memory for the number of elements and calls
 * robot_hardware__msg__JupiterFeedback__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
bool
robot_hardware__msg__JupiterFeedback__Sequence__init(robot_hardware__msg__JupiterFeedback__Sequence * array, size_t size);

/// Finalize array of msg/JupiterFeedback messages.
/**
 * It calls
 * robot_hardware__msg__JupiterFeedback__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
void
robot_hardware__msg__JupiterFeedback__Sequence__fini(robot_hardware__msg__JupiterFeedback__Sequence * array);

/// Create array of msg/JupiterFeedback messages.
/**
 * It allocates the memory for the array and calls
 * robot_hardware__msg__JupiterFeedback__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
robot_hardware__msg__JupiterFeedback__Sequence *
robot_hardware__msg__JupiterFeedback__Sequence__create(size_t size);

/// Destroy array of msg/JupiterFeedback messages.
/**
 * It calls
 * robot_hardware__msg__JupiterFeedback__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
void
robot_hardware__msg__JupiterFeedback__Sequence__destroy(robot_hardware__msg__JupiterFeedback__Sequence * array);

/// Check for msg/JupiterFeedback message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
bool
robot_hardware__msg__JupiterFeedback__Sequence__are_equal(const robot_hardware__msg__JupiterFeedback__Sequence * lhs, const robot_hardware__msg__JupiterFeedback__Sequence * rhs);

/// Copy an array of msg/JupiterFeedback messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_robot_hardware
bool
robot_hardware__msg__JupiterFeedback__Sequence__copy(
  const robot_hardware__msg__JupiterFeedback__Sequence * input,
  robot_hardware__msg__JupiterFeedback__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_HARDWARE__MSG__DETAIL__JUPITER_FEEDBACK__FUNCTIONS_H_
