#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cstring>
#include <stdexcept>
#include <string>

#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/socket.h>
#include <unistd.h>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "interfaces/msg/can_frame.hpp"

namespace robot_hardware
{
using namespace std::chrono_literals;
using Frame = interfaces::msg::CanFrame;

class Canable final : public rclcpp::Node
{
public:
  explicit Canable(const rclcpp::NodeOptions & options)
  : Node("canable", options)
  {
    interface_ = declare_parameter<std::string>("can_interface", "can0");
    if (interface_.empty() || interface_.size() >= IFNAMSIZ) {
      throw std::invalid_argument("can_interface must be a valid Linux interface name");
    }

    receive_ = create_publisher<Frame>("can/receive", 100);
    transmit_ = create_subscription<Frame>(
      "can/transmit", 100, [this](const Frame & frame) {send(frame);});
    receive_timer_ = create_wall_timer(5ms, [this] {poll_bus();});
    receive_timer_->cancel();
    reconnect_timer_ = create_wall_timer(1s, [this] {connect();});
    connect();
  }

  ~Canable() override {close_bus();}

private:
  void close_bus()
  {
    if (socket_ >= 0) {
      ::close(socket_);
      socket_ = -1;
    }
  }

  void connect()
  {
    const unsigned int index = ::if_nametoindex(interface_.c_str());
    if (index == 0) {
      RCLCPP_WARN_THROTTLE(
        get_logger(), *get_clock(), 5000, "Waiting for SocketCAN interface %s", interface_.c_str());
      return;
    }

    socket_ = ::socket(PF_CAN, SOCK_RAW | SOCK_NONBLOCK | SOCK_CLOEXEC, CAN_RAW);
    if (socket_ < 0) {
      bus_error("socket", errno);
      return;
    }

    sockaddr_can address{};
    address.can_family = AF_CAN;
    address.can_ifindex = static_cast<int>(index);
    if (::bind(socket_, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) < 0) {
      bus_error("bind", errno);
      return;
    }
    reconnect_timer_->cancel();
    receive_timer_->reset();
    RCLCPP_INFO(get_logger(), "Classic CAN bridge bound to %s", interface_.c_str());
  }

  void bus_error(const char * operation, int error)
  {
    RCLCPP_WARN_THROTTLE(
      get_logger(), *get_clock(), 5000, "%s on %s: %s",
      operation, interface_.c_str(), std::strerror(error));
    close_bus();
    receive_timer_->cancel();
    if (reconnect_timer_->is_canceled()) {
      reconnect_timer_->reset();
    }
  }

  void poll_bus()
  {
    if (socket_ < 0) {
      return;
    }

    // Bound the work per timer callback so outgoing ROS messages can also run.
    for (unsigned int i = 0; i < 256; ++i) {
      can_frame raw{};
      const auto bytes = ::recv(socket_, &raw, sizeof(raw), 0);
      if (bytes < 0) {
        const int error = errno;
        if (error != EAGAIN && error != EWOULDBLOCK && error != EINTR) {
          bus_error("receive", error);
        }
        return;
      }
      if (bytes != sizeof(raw) || (raw.can_id & CAN_ERR_FLAG) || raw.len > CAN_MAX_DLEN) {
        continue;
      }

      Frame frame;
      frame.is_extended = (raw.can_id & CAN_EFF_FLAG) != 0;
      frame.is_rtr = (raw.can_id & CAN_RTR_FLAG) != 0;
      frame.id = raw.can_id & (frame.is_extended ? CAN_EFF_MASK : CAN_SFF_MASK);
      frame.dlc = raw.len;
      if (!frame.is_rtr) {
        std::copy_n(raw.data, frame.dlc, frame.data.begin());
      }
      receive_->publish(frame);
    }
  }

  void send(const Frame & frame)
  {
    const auto mask = frame.is_extended ? CAN_EFF_MASK : CAN_SFF_MASK;
    if (frame.id > mask || frame.dlc > CAN_MAX_DLEN) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 5000, "Invalid CAN identifier or DLC");
      return;
    }
    if (socket_ < 0) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 5000, "CAN interface unavailable; TX dropped");
      return;
    }

    can_frame raw{};
    raw.can_id = frame.id;
    if (frame.is_extended) {
      raw.can_id |= CAN_EFF_FLAG;
    }
    if (frame.is_rtr) {
      raw.can_id |= CAN_RTR_FLAG;
    } else {
      std::copy_n(frame.data.begin(), frame.dlc, raw.data);
    }
    raw.len = frame.dlc;
    if (::send(socket_, &raw, sizeof(raw), 0) != sizeof(raw)) {
      const int error = errno;
      if (error == ENOBUFS || error == EAGAIN || error == EWOULDBLOCK || error == EINTR) {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 5000, "CAN transmit busy; TX dropped");
      } else {
        bus_error("transmit", error);
      }
    }
  }

  std::string interface_;
  int socket_{-1};
  rclcpp::Publisher<Frame>::SharedPtr receive_;
  rclcpp::Subscription<Frame>::SharedPtr transmit_;
  rclcpp::TimerBase::SharedPtr receive_timer_;
  rclcpp::TimerBase::SharedPtr reconnect_timer_;
};
}  // namespace robot_hardware

RCLCPP_COMPONENTS_REGISTER_NODE(robot_hardware::Canable)
