// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from robot_hardware:msg/OberonEncoders.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "robot_hardware/msg/detail/oberon_encoders__struct.h"
#include "robot_hardware/msg/detail/oberon_encoders__functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool robot_hardware__msg__oberon_encoders__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[51];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("robot_hardware.msg._oberon_encoders.OberonEncoders", full_classname_dest, 50) == 0);
  }
  robot_hardware__msg__OberonEncoders * ros_message = _ros_message;
  {  // enc1
    PyObject * field = PyObject_GetAttrString(_pymsg, "enc1");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enc1 = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // enc2
    PyObject * field = PyObject_GetAttrString(_pymsg, "enc2");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enc2 = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * robot_hardware__msg__oberon_encoders__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of OberonEncoders */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("robot_hardware.msg._oberon_encoders");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "OberonEncoders");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  robot_hardware__msg__OberonEncoders * ros_message = (robot_hardware__msg__OberonEncoders *)raw_ros_message;
  {  // enc1
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->enc1);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enc1", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enc2
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->enc2);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enc2", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
