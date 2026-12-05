#ifndef ROBOT_HARDWARE__CANABLE_HPP_
#define ROBOT_HARDWARE__CANABLE_HPP_

#include <string>

#include "interfaces/msg/can_frame.hpp"
#include "rclcpp/rclcpp.hpp"

namespace robot_hardware
{
class Canable final : public rclcpp::Node
{
  using Frame = interfaces::msg::CanFrame;

public:
  explicit Canable(const rclcpp::NodeOptions & options);

  ~Canable() override;

private:
  void close_bus();
  void connect();
  void bus_error(const char * operation, int error);
  void poll_bus();
  void send(const Frame & frame);

  std::string interface_;
  int socket_{-1};
  rclcpp::Publisher<Frame>::SharedPtr receive_;
  rclcpp::Subscription<Frame>::SharedPtr transmit_;
  rclcpp::TimerBase::SharedPtr receive_timer_;
  rclcpp::TimerBase::SharedPtr reconnect_timer_;
};
}  // namespace robot_hardware

#endif  // ROBOT_HARDWARE__CANABLE_HPP_
