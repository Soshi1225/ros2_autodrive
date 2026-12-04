#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "robot_hardware__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__CanFrame() -> *const std::ffi::c_void;
}

#[link(name = "robot_hardware__rosidl_generator_c")]
extern "C" {
    fn robot_hardware__msg__CanFrame__init(msg: *mut CanFrame) -> bool;
    fn robot_hardware__msg__CanFrame__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<CanFrame>, size: usize) -> bool;
    fn robot_hardware__msg__CanFrame__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<CanFrame>);
    fn robot_hardware__msg__CanFrame__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<CanFrame>, out_seq: *mut rosidl_runtime_rs::Sequence<CanFrame>) -> bool;
}

// Corresponds to robot_hardware__msg__CanFrame
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Classic CAN arbitration identifier (11-bit standard or 29-bit extended).

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct CanFrame {

    // This member is not documented.
    #[allow(missing_docs)]
    pub id: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub is_extended: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub is_rtr: bool,

    /// Payload length for a data frame, requested length for a remote frame.
    pub dlc: u8,

    /// Only the first dlc bytes are used. Remote frames carry no payload.
    pub data: [u8; 8],

}



impl Default for CanFrame {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_hardware__msg__CanFrame__init(&mut msg as *mut _) {
        panic!("Call to robot_hardware__msg__CanFrame__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for CanFrame {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__CanFrame__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__CanFrame__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__CanFrame__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for CanFrame {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for CanFrame where Self: Sized {
  const TYPE_NAME: &'static str = "robot_hardware/msg/CanFrame";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__CanFrame() }
  }
}


#[link(name = "robot_hardware__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__EarielPosition() -> *const std::ffi::c_void;
}

#[link(name = "robot_hardware__rosidl_generator_c")]
extern "C" {
    fn robot_hardware__msg__EarielPosition__init(msg: *mut EarielPosition) -> bool;
    fn robot_hardware__msg__EarielPosition__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<EarielPosition>, size: usize) -> bool;
    fn robot_hardware__msg__EarielPosition__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<EarielPosition>);
    fn robot_hardware__msg__EarielPosition__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<EarielPosition>, out_seq: *mut rosidl_runtime_rs::Sequence<EarielPosition>) -> bool;
}

// Corresponds to robot_hardware__msg__EarielPosition
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Raw counts from CAN ID 0x103.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EarielPosition {

    // This member is not documented.
    #[allow(missing_docs)]
    pub x: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub y: i32,

}



impl Default for EarielPosition {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_hardware__msg__EarielPosition__init(&mut msg as *mut _) {
        panic!("Call to robot_hardware__msg__EarielPosition__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for EarielPosition {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__EarielPosition__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__EarielPosition__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__EarielPosition__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for EarielPosition {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for EarielPosition where Self: Sized {
  const TYPE_NAME: &'static str = "robot_hardware/msg/EarielPosition";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__EarielPosition() }
  }
}


#[link(name = "robot_hardware__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__EarielYawPitch() -> *const std::ffi::c_void;
}

#[link(name = "robot_hardware__rosidl_generator_c")]
extern "C" {
    fn robot_hardware__msg__EarielYawPitch__init(msg: *mut EarielYawPitch) -> bool;
    fn robot_hardware__msg__EarielYawPitch__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<EarielYawPitch>, size: usize) -> bool;
    fn robot_hardware__msg__EarielYawPitch__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<EarielYawPitch>);
    fn robot_hardware__msg__EarielYawPitch__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<EarielYawPitch>, out_seq: *mut rosidl_runtime_rs::Sequence<EarielYawPitch>) -> bool;
}

// Corresponds to robot_hardware__msg__EarielYawPitch
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Raw firmware angular units from CAN ID 0x104.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EarielYawPitch {

    // This member is not documented.
    #[allow(missing_docs)]
    pub yaw: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub pitch: f32,

}



impl Default for EarielYawPitch {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_hardware__msg__EarielYawPitch__init(&mut msg as *mut _) {
        panic!("Call to robot_hardware__msg__EarielYawPitch__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for EarielYawPitch {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__EarielYawPitch__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__EarielYawPitch__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__EarielYawPitch__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for EarielYawPitch {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for EarielYawPitch where Self: Sized {
  const TYPE_NAME: &'static str = "robot_hardware/msg/EarielYawPitch";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__EarielYawPitch() }
  }
}


#[link(name = "robot_hardware__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__JupiterCommand() -> *const std::ffi::c_void;
}

#[link(name = "robot_hardware__rosidl_generator_c")]
extern "C" {
    fn robot_hardware__msg__JupiterCommand__init(msg: *mut JupiterCommand) -> bool;
    fn robot_hardware__msg__JupiterCommand__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<JupiterCommand>, size: usize) -> bool;
    fn robot_hardware__msg__JupiterCommand__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<JupiterCommand>);
    fn robot_hardware__msg__JupiterCommand__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<JupiterCommand>, out_seq: *mut rosidl_runtime_rs::Sequence<JupiterCommand>) -> bool;
}

// Corresponds to robot_hardware__msg__JupiterCommand
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JupiterCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_id: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub target_current: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub target_rpm: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub target_position: i32,

    /// Firmware mode, 0 through 3.
    pub mode: u8,

}



impl Default for JupiterCommand {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_hardware__msg__JupiterCommand__init(&mut msg as *mut _) {
        panic!("Call to robot_hardware__msg__JupiterCommand__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for JupiterCommand {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterCommand__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterCommand__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterCommand__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for JupiterCommand {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for JupiterCommand where Self: Sized {
  const TYPE_NAME: &'static str = "robot_hardware/msg/JupiterCommand";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__JupiterCommand() }
  }
}


#[link(name = "robot_hardware__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__JupiterConfiguration() -> *const std::ffi::c_void;
}

#[link(name = "robot_hardware__rosidl_generator_c")]
extern "C" {
    fn robot_hardware__msg__JupiterConfiguration__init(msg: *mut JupiterConfiguration) -> bool;
    fn robot_hardware__msg__JupiterConfiguration__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<JupiterConfiguration>, size: usize) -> bool;
    fn robot_hardware__msg__JupiterConfiguration__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<JupiterConfiguration>);
    fn robot_hardware__msg__JupiterConfiguration__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<JupiterConfiguration>, out_seq: *mut rosidl_runtime_rs::Sequence<JupiterConfiguration>) -> bool;
}

// Corresponds to robot_hardware__msg__JupiterConfiguration
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JupiterConfiguration {

    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_id: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub operation: u8,

    /// Signed fixed-point gains (gain multiplied by 1000).
    pub kp: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ki: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub kd: i16,

    /// 0 for M2006, 1 for M3508.
    pub motor_type: u8,

}

impl JupiterConfiguration {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const RPM_PID: u8 = 0;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const POSITION_PID: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const RESET_POSITION: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const MOTOR_TYPE: u8 = 3;

}


impl Default for JupiterConfiguration {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_hardware__msg__JupiterConfiguration__init(&mut msg as *mut _) {
        panic!("Call to robot_hardware__msg__JupiterConfiguration__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for JupiterConfiguration {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterConfiguration__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterConfiguration__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterConfiguration__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for JupiterConfiguration {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for JupiterConfiguration where Self: Sized {
  const TYPE_NAME: &'static str = "robot_hardware/msg/JupiterConfiguration";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__JupiterConfiguration() }
  }
}


#[link(name = "robot_hardware__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__JupiterFeedback() -> *const std::ffi::c_void;
}

#[link(name = "robot_hardware__rosidl_generator_c")]
extern "C" {
    fn robot_hardware__msg__JupiterFeedback__init(msg: *mut JupiterFeedback) -> bool;
    fn robot_hardware__msg__JupiterFeedback__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<JupiterFeedback>, size: usize) -> bool;
    fn robot_hardware__msg__JupiterFeedback__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<JupiterFeedback>);
    fn robot_hardware__msg__JupiterFeedback__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<JupiterFeedback>, out_seq: *mut rosidl_runtime_rs::Sequence<JupiterFeedback>) -> bool;
}

// Corresponds to robot_hardware__msg__JupiterFeedback
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JupiterFeedback {

    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_id: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub current: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub rpm: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub position: i32,

}



impl Default for JupiterFeedback {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_hardware__msg__JupiterFeedback__init(&mut msg as *mut _) {
        panic!("Call to robot_hardware__msg__JupiterFeedback__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for JupiterFeedback {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterFeedback__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterFeedback__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_hardware__msg__JupiterFeedback__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for JupiterFeedback {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for JupiterFeedback where Self: Sized {
  const TYPE_NAME: &'static str = "robot_hardware/msg/JupiterFeedback";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_hardware__msg__JupiterFeedback() }
  }
}


