#include <chrono>
#include <cmath>
#include <mutex>
#include <stdexcept>

#include "geometry_msgs/msg/twist_stamped.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"

namespace joy_to_twist
{

class joy_to_twist : public rclcpp::Node
{
public:
  explicit joy_to_twist(const rclcpp::NodeOptions & node_options);

private:
  void joy_callback(sensor_msgs::msg::Joy::SharedPtr msg);
  void timeout_callback();
  void update_speed_limit(const sensor_msgs::msg::Joy & joy);

  double max_xy_speed_m_s_;
  double slow_max_xy_speed_m_s_;
  double max_yaw_speed_rad_s_;
  double slow_max_yaw_speed_rad_s_;
  double joy_timeout_sec_;
  bool enable_speed_limit_release_;
  int left_stick_release_button_;
  int left_stick_x_axis_;
  int left_stick_y_axis_;
  double left_stick_motion_threshold_;

  bool timeout_zero_published_{false};
  bool last_release_button_pressed_{false};
  bool speed_limit_release_active_{false};
  bool motion_seen_since_release_{false};
  std::chrono::steady_clock::time_point last_joy_received_time_;
  std::mutex timeout_mutex_;

  rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr twist_publisher_;
  rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_subscriber_;
  rclcpp::TimerBase::SharedPtr timeout_timer_;
};

joy_to_twist::joy_to_twist(const rclcpp::NodeOptions & node_options)
: Node("joy_to_twist", node_options)
{
  twist_publisher_ = create_publisher<geometry_msgs::msg::TwistStamped>("command_velocity", 1);
  joy_subscriber_ = create_subscription<sensor_msgs::msg::Joy>(
    "joy", rclcpp::SensorDataQoS().keep_last(1),
    [this](sensor_msgs::msg::Joy::SharedPtr message) {joy_callback(message);});

  max_xy_speed_m_s_ = declare_parameter<double>("max_xy_speed_m_s", 2.0);
  slow_max_xy_speed_m_s_ = declare_parameter<double>("slow_max_xy_speed_m_s", 1.0);
  max_yaw_speed_rad_s_ = declare_parameter<double>("max_yaw_speed_rad_s", 6.2830);
  slow_max_yaw_speed_rad_s_ = declare_parameter<double>("slow_max_yaw_speed_rad_s", 3.1415);
  joy_timeout_sec_ = declare_parameter<double>("joy_timeout_sec", 0.5);
  enable_speed_limit_release_ = declare_parameter<bool>("enable_speed_limit_release", true);
  left_stick_release_button_ = declare_parameter("left_stick_release_button", 7);
  left_stick_x_axis_ = declare_parameter("left_stick_x_axis", 0);
  left_stick_y_axis_ = declare_parameter("left_stick_y_axis", 1);
  left_stick_motion_threshold_ = declare_parameter<double>("left_stick_motion_threshold", 0.1);

  if (!std::isfinite(joy_timeout_sec_) || joy_timeout_sec_ < 0.0) {
    throw std::runtime_error("joy_timeout_sec must be finite and non-negative.");
  }
  last_joy_received_time_ = std::chrono::steady_clock::now();
  if (joy_timeout_sec_ > 0.0) {
    timeout_timer_ = create_wall_timer(std::chrono::milliseconds(10), [this] {timeout_callback();});
  }

  RCLCPP_INFO(get_logger(), "joy_to_twist node has been initialized.");
  RCLCPP_INFO(get_logger(), "max_xy_speed_m_s: %.2f", max_xy_speed_m_s_);
  RCLCPP_INFO(get_logger(), "slow_max_xy_speed_m_s: %.2f", slow_max_xy_speed_m_s_);
  RCLCPP_INFO(get_logger(), "max_yaw_speed_rad_s: %.4f", max_yaw_speed_rad_s_);
  RCLCPP_INFO(get_logger(), "slow_max_yaw_speed_rad_s: %.4f", slow_max_yaw_speed_rad_s_);
  RCLCPP_INFO(get_logger(), "enable_speed_limit_release: %s", enable_speed_limit_release_ ? "true" : "false");
  RCLCPP_INFO(get_logger(), "joy_timeout_sec: %.3f", joy_timeout_sec_);
}

void joy_to_twist::joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
{
  if (msg->axes.size() < 3 || !std::isfinite(msg->axes[0]) ||
    !std::isfinite(msg->axes[1]) || !std::isfinite(msg->axes[2]))
  {
    return;
  }

  std::lock_guard<std::mutex> lock(timeout_mutex_);
  last_joy_received_time_ = std::chrono::steady_clock::now();
  timeout_zero_published_ = false;

  update_speed_limit(*msg);

  geometry_msgs::msg::TwistStamped twist_msg;
  twist_msg.header.stamp = now();
  twist_msg.header.frame_id = "command/base_link";
  const bool use_slow_speed = enable_speed_limit_release_ && !speed_limit_release_active_;
  const double xy_speed = use_slow_speed ? slow_max_xy_speed_m_s_ : max_xy_speed_m_s_;
  const double yaw_speed = use_slow_speed ? slow_max_yaw_speed_rad_s_ : max_yaw_speed_rad_s_;
  const auto apply_deadzone = [this](float axis) {
    return std::abs(axis) > left_stick_motion_threshold_ ? axis : 0.0F;
  };
  twist_msg.twist.linear.x = apply_deadzone(msg->axes[1]) * xy_speed;
  twist_msg.twist.linear.y = apply_deadzone(msg->axes[0]) * xy_speed;
  twist_msg.twist.angular.z = apply_deadzone(msg->axes[2]) * yaw_speed;
  twist_publisher_->publish(twist_msg);
}

void joy_to_twist::update_speed_limit(const sensor_msgs::msg::Joy & joy)
{
  const auto button = static_cast<std::size_t>(left_stick_release_button_);
  const bool pressed = left_stick_release_button_ >= 0 &&
    button < joy.buttons.size() && joy.buttons[button] != 0;
  const bool pressed_now = pressed && !last_release_button_pressed_;
  last_release_button_pressed_ = pressed;

  if (!enable_speed_limit_release_) {
    speed_limit_release_active_ = false;
    return;
  }

  const auto x_axis = static_cast<std::size_t>(left_stick_x_axis_);
  const auto y_axis = static_cast<std::size_t>(left_stick_y_axis_);
  const bool has_stick = left_stick_x_axis_ >= 0 && left_stick_y_axis_ >= 0 &&
    x_axis < joy.axes.size() && y_axis < joy.axes.size();
  const double yaw = std::abs(joy.axes[2]);
  const double threshold = left_stick_motion_threshold_;
  const bool moving = yaw > threshold ||
    (has_stick && (std::abs(joy.axes[x_axis]) > threshold ||
    std::abs(joy.axes[y_axis]) > threshold));
  const bool stopped = has_stick && yaw <= threshold &&
    std::abs(joy.axes[x_axis]) <= threshold && std::abs(joy.axes[y_axis]) <= threshold;

  if (pressed_now) {
    speed_limit_release_active_ = true;
    motion_seen_since_release_ = moving;
  } else if (speed_limit_release_active_) {
    motion_seen_since_release_ = motion_seen_since_release_ || moving;
    if (motion_seen_since_release_ && stopped) {
      speed_limit_release_active_ = false;
    }
  }
}

void joy_to_twist::timeout_callback()
{
  std::lock_guard<std::mutex> lock(timeout_mutex_);
  const auto elapsed = std::chrono::steady_clock::now() - last_joy_received_time_;
  if (timeout_zero_published_ || elapsed < std::chrono::duration<double>(joy_timeout_sec_)) {
    return;
  }

  geometry_msgs::msg::TwistStamped stop_twist;
  stop_twist.header.stamp = now();
  stop_twist.header.frame_id = "command/base_link";
  twist_publisher_->publish(stop_twist);
  timeout_zero_published_ = true;
  RCLCPP_WARN(get_logger(), "No joy message received for %.3f seconds; publishing a zero velocity command.", joy_timeout_sec_);
}

}  // namespace joy_to_twist

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(joy_to_twist::joy_to_twist)
