#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to robot_hardware__msg__CanFrame
/// Classic CAN arbitration identifier (11-bit standard or 29-bit extended).

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::CanFrame::default())
  }
}

impl rosidl_runtime_rs::Message for CanFrame {
  type RmwMsg = super::msg::rmw::CanFrame;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        id: msg.id,
        is_extended: msg.is_extended,
        is_rtr: msg.is_rtr,
        dlc: msg.dlc,
        data: msg.data,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      id: msg.id,
      is_extended: msg.is_extended,
      is_rtr: msg.is_rtr,
      dlc: msg.dlc,
        data: msg.data,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      id: msg.id,
      is_extended: msg.is_extended,
      is_rtr: msg.is_rtr,
      dlc: msg.dlc,
      data: msg.data,
    }
  }
}


// Corresponds to robot_hardware__msg__EarielPosition
/// Raw counts from CAN ID 0x103.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::EarielPosition::default())
  }
}

impl rosidl_runtime_rs::Message for EarielPosition {
  type RmwMsg = super::msg::rmw::EarielPosition;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        x: msg.x,
        y: msg.y,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      x: msg.x,
      y: msg.y,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      x: msg.x,
      y: msg.y,
    }
  }
}


// Corresponds to robot_hardware__msg__EarielYawPitch
/// Raw firmware angular units from CAN ID 0x104.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::EarielYawPitch::default())
  }
}

impl rosidl_runtime_rs::Message for EarielYawPitch {
  type RmwMsg = super::msg::rmw::EarielYawPitch;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        yaw: msg.yaw,
        pitch: msg.pitch,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      yaw: msg.yaw,
      pitch: msg.pitch,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      yaw: msg.yaw,
      pitch: msg.pitch,
    }
  }
}


// Corresponds to robot_hardware__msg__JupiterCommand

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::JupiterCommand::default())
  }
}

impl rosidl_runtime_rs::Message for JupiterCommand {
  type RmwMsg = super::msg::rmw::JupiterCommand;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        motor_id: msg.motor_id,
        target_current: msg.target_current,
        target_rpm: msg.target_rpm,
        target_position: msg.target_position,
        mode: msg.mode,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      motor_id: msg.motor_id,
      target_current: msg.target_current,
      target_rpm: msg.target_rpm,
      target_position: msg.target_position,
      mode: msg.mode,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      motor_id: msg.motor_id,
      target_current: msg.target_current,
      target_rpm: msg.target_rpm,
      target_position: msg.target_position,
      mode: msg.mode,
    }
  }
}


// Corresponds to robot_hardware__msg__JupiterConfiguration

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::JupiterConfiguration::default())
  }
}

impl rosidl_runtime_rs::Message for JupiterConfiguration {
  type RmwMsg = super::msg::rmw::JupiterConfiguration;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        motor_id: msg.motor_id,
        operation: msg.operation,
        kp: msg.kp,
        ki: msg.ki,
        kd: msg.kd,
        motor_type: msg.motor_type,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      motor_id: msg.motor_id,
      operation: msg.operation,
      kp: msg.kp,
      ki: msg.ki,
      kd: msg.kd,
      motor_type: msg.motor_type,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      motor_id: msg.motor_id,
      operation: msg.operation,
      kp: msg.kp,
      ki: msg.ki,
      kd: msg.kd,
      motor_type: msg.motor_type,
    }
  }
}


// Corresponds to robot_hardware__msg__JupiterFeedback

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::JupiterFeedback::default())
  }
}

impl rosidl_runtime_rs::Message for JupiterFeedback {
  type RmwMsg = super::msg::rmw::JupiterFeedback;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        motor_id: msg.motor_id,
        current: msg.current,
        rpm: msg.rpm,
        position: msg.position,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      motor_id: msg.motor_id,
      current: msg.current,
      rpm: msg.rpm,
      position: msg.position,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      motor_id: msg.motor_id,
      current: msg.current,
      rpm: msg.rpm,
      position: msg.position,
    }
  }
}


