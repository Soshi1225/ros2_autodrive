#include <chrono>
#include <cmath>
#include <cstdint>
#include <future>
#include <optional>

#include "geometry_msgs/msg/twist.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include "tf2/utils.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

namespace robot_controller
{
using Twist = geometry_msgs::msg::Twist;
using TwistStamped = geometry_msgs::msg::TwistStamped;
using CancelNavigation = std_srvs::srv::Trigger;
using CancelClient = rclcpp::Client<CancelNavigation>;
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;
constexpr auto command_timeout = 500ms;

struct VelocityCommand
{
  Twist velocity;
  Clock::time_point received_at;
};

bool is_manual_motion(const Twist & velocity)
{
  return std::isfinite(velocity.linear.x) && std::isfinite(velocity.linear.y) &&
         std::isfinite(velocity.angular.z) &&
         (velocity.linear.x != 0.0 || velocity.linear.y != 0.0 || velocity.angular.z != 0.0);
}

class VelocitySelector : public rclcpp::Node
{
public:
  explicit VelocitySelector(const rclcpp::NodeOptions & options)
  : Node("velocity_selector", options), tf_buffer_(get_clock()), tf_listener_(tf_buffer_)
  {
    const auto qos = rclcpp::QoS(1);
    cancel_client_ = create_client<CancelNavigation>("cancel_navigation");
    output_ = create_publisher<Twist>("cmd_vel", qos);
    navigation_ = create_subscription<Twist>(
      "cmd_vel_navigation", qos, [this](const Twist & msg) {
        const auto now = Clock::now();
        if (!manual_active(now) && !cancel_required_) {
          navigation_command_ = VelocityCommand{msg, now};
        }
      });
    joy_ = create_subscription<TwistStamped>(
      "command_velocity", qos, [this](const TwistStamped & msg) {
        if (is_manual_motion(msg.twist)) {
          const auto now = Clock::now();
          if (!manual_active(now)) {
            navigation_command_.reset();
            cancel_required_ = true;
            ++manual_takeovers_;
          }
          manual_command_ = VelocityCommand{msg.twist, now};
        } else {
          manual_command_.reset();
        }
      });
    timer_ = create_wall_timer(20ms, [this] {publish_velocity();});
  }

private:
  bool manual_active(Clock::time_point now) const
  {
    return manual_command_ && now - manual_command_->received_at < command_timeout;
  }

  void update_cancellation(Clock::time_point now)
  {
    if (cancel_request_) {
      if (cancel_request_->wait_for(0s) == std::future_status::ready) {
        cancel_required_ = !cancel_request_->get()->success ||
          cancel_sent_for_ != manual_takeovers_;
      } else if (now - cancel_sent_at_ < 1s) {
        return;
      } else {
        cancel_client_->remove_pending_request(*cancel_request_);
      }
      cancel_request_.reset();
    }
    if (cancel_required_ && cancel_client_->service_is_ready()) {
      cancel_request_.emplace(
        cancel_client_->async_send_request(std::make_shared<CancelNavigation::Request>()));
      cancel_sent_at_ = now;
      cancel_sent_for_ = manual_takeovers_;
    }
  }

  Twist manual_velocity_in_base(const Twist & input)
  {
    Twist output;
    output.angular.z = -input.angular.z;
    if (input.linear.x == 0.0 && input.linear.y == 0.0) {
      return output;
    }

    try {
      const auto transform = tf_buffer_.lookupTransform("map", "base_link", tf2::TimePointZero);
      const rclcpp::Time stamp(transform.header.stamp, get_clock()->get_clock_type());
      if (stamp.nanoseconds() != 0 && this->now() - stamp > rclcpp::Duration(command_timeout)) {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 2000, "Map heading is stale");
        return output;
      }

      const auto & q = transform.transform.rotation;
      const double yaw = tf2::getYaw(tf2::Quaternion(q.x, q.y, q.z, q.w));
      // Joystick axes are forward-positive and left-positive. Map axes point left and toward the operator.
      const double map_x = input.linear.y;
      const double map_y = -input.linear.x;
      output.linear.x = std::cos(yaw) * map_x + std::sin(yaw) * map_y;
      output.linear.y = -std::sin(yaw) * map_x + std::cos(yaw) * map_y;
    } catch (const tf2::TransformException &) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 2000, "Map heading is unavailable");
    }
    return output;
  }

  void publish_velocity()
  {
    const auto now = Clock::now();
    update_cancellation(now);
    if (manual_active(now)) {
      output_->publish(manual_velocity_in_base(manual_command_->velocity));
    } else if (!cancel_required_ && navigation_command_ &&
      now - navigation_command_->received_at < command_timeout)
    {
      output_->publish(navigation_command_->velocity);
    } else {
      output_->publish(Twist{});
    }
  }

  tf2_ros::Buffer tf_buffer_;
  tf2_ros::TransformListener tf_listener_;
  bool cancel_required_{false};
  std::uint64_t manual_takeovers_{0};
  std::uint64_t cancel_sent_for_{0};
  Clock::time_point cancel_sent_at_{};
  CancelClient::SharedPtr cancel_client_;
  std::optional<CancelClient::FutureAndRequestId> cancel_request_;
  std::optional<VelocityCommand> navigation_command_;
  std::optional<VelocityCommand> manual_command_;
  rclcpp::Publisher<Twist>::SharedPtr output_;
  rclcpp::Subscription<Twist>::SharedPtr navigation_;
  rclcpp::Subscription<TwistStamped>::SharedPtr joy_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(robot_controller::VelocitySelector)
