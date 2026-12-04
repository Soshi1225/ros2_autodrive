# generated from rosidl_generator_py/resource/_idl.py.em
# with input from robot_hardware:msg/JupiterCommand.idl
# generated code does not contain a copyright notice

# This is being done at the module level and not on the instance level to avoid looking
# for the same variable multiple times on each instance. This variable is not supposed to
# change during runtime so it makes sense to only look for it once.
from os import getenv

ros_python_check_fields = getenv('ROS_PYTHON_CHECK_FIELDS', default='')


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_JupiterCommand(type):
    """Metaclass of message 'JupiterCommand'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('robot_hardware')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'robot_hardware.msg.JupiterCommand')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__jupiter_command
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__jupiter_command
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__jupiter_command
            cls._TYPE_SUPPORT = module.type_support_msg__msg__jupiter_command
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__jupiter_command

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class JupiterCommand(metaclass=Metaclass_JupiterCommand):
    """Message class 'JupiterCommand'."""

    __slots__ = [
        '_motor_id',
        '_target_current',
        '_target_rpm',
        '_target_position',
        '_mode',
        '_check_fields',
    ]

    _fields_and_field_types = {
        'motor_id': 'uint8',
        'target_current': 'int16',
        'target_rpm': 'int16',
        'target_position': 'int32',
        'mode': 'uint8',
    }

    # This attribute is used to store an rosidl_parser.definition variable
    # related to the data type of each of the components the message.
    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('int16'),  # noqa: E501
        rosidl_parser.definition.BasicType('int16'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        if 'check_fields' in kwargs:
            self._check_fields = kwargs['check_fields']
        else:
            self._check_fields = ros_python_check_fields == '1'
        if self._check_fields:
            assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
                'Invalid arguments passed to constructor: %s' % \
                ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.motor_id = kwargs.get('motor_id', int())
        self.target_current = kwargs.get('target_current', int())
        self.target_rpm = kwargs.get('target_rpm', int())
        self.target_position = kwargs.get('target_position', int())
        self.mode = kwargs.get('mode', int())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.get_fields_and_field_types().keys(), self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    if self._check_fields:
                        assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.motor_id != other.motor_id:
            return False
        if self.target_current != other.target_current:
            return False
        if self.target_rpm != other.target_rpm:
            return False
        if self.target_position != other.target_position:
            return False
        if self.mode != other.mode:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def motor_id(self):
        """Message field 'motor_id'."""
        return self._motor_id

    @motor_id.setter
    def motor_id(self, value):
        if self._check_fields:
            assert \
                isinstance(value, int), \
                "The 'motor_id' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'motor_id' field must be an unsigned integer in [0, 255]"
        self._motor_id = value

    @builtins.property
    def target_current(self):
        """Message field 'target_current'."""
        return self._target_current

    @target_current.setter
    def target_current(self, value):
        if self._check_fields:
            assert \
                isinstance(value, int), \
                "The 'target_current' field must be of type 'int'"
            assert value >= -32768 and value < 32768, \
                "The 'target_current' field must be an integer in [-32768, 32767]"
        self._target_current = value

    @builtins.property
    def target_rpm(self):
        """Message field 'target_rpm'."""
        return self._target_rpm

    @target_rpm.setter
    def target_rpm(self, value):
        if self._check_fields:
            assert \
                isinstance(value, int), \
                "The 'target_rpm' field must be of type 'int'"
            assert value >= -32768 and value < 32768, \
                "The 'target_rpm' field must be an integer in [-32768, 32767]"
        self._target_rpm = value

    @builtins.property
    def target_position(self):
        """Message field 'target_position'."""
        return self._target_position

    @target_position.setter
    def target_position(self, value):
        if self._check_fields:
            assert \
                isinstance(value, int), \
                "The 'target_position' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'target_position' field must be an integer in [-2147483648, 2147483647]"
        self._target_position = value

    @builtins.property
    def mode(self):
        """Message field 'mode'."""
        return self._mode

    @mode.setter
    def mode(self, value):
        if self._check_fields:
            assert \
                isinstance(value, int), \
                "The 'mode' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'mode' field must be an unsigned integer in [0, 255]"
        self._mode = value
