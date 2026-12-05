#include <cmath>
#include <optional>
#include <stdexcept>
#include <string>

#include "geometry_msgs/msg/transform_stamped.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "interfaces/msg/arial_position.hpp"
#include "interfaces/msg/arial_yaw_pitch.hpp"
#include "tf2_ros/transform_broadcaster.hpp"

namespace sensor
{
class ArialOdometry final : public rclcpp::Node
{
public:
  explicit ArialOdometry(const rclcpp::NodeOptions & options)
  : Node("arial_odometry", options),
    x_scale_(declare_parameter("x_m_per_count", 0.0)),
    y_scale_(declare_parameter("y_m_per_count", 0.0)),
    yaw_scale_(declare_parameter("yaw_rad_per_unit", 0.0)),
    yaw_offset_(declare_parameter("yaw_offset_rad", 0.0)),
    max_age_(declare_parameter("max_sample_age", 0.2)),
    odom_frame_(declare_parameter<std::string>("odom_frame", "odom")),
    base_frame_(declare_parameter<std::string>("base_frame", "base_link"))
  {
    if (!std::isfinite(x_scale_) || x_scale_ == 0.0 ||
      !std::isfinite(y_scale_) || y_scale_ == 0.0 ||
      !std::isfinite(yaw_scale_) || yaw_scale_ == 0.0 ||
      !std::isfinite(yaw_offset_) || !std::isfinite(max_age_) || max_age_ <= 0.0 ||
      odom_frame_.empty() || base_frame_.empty() || odom_frame_ == base_frame_)
    {
      throw std::invalid_argument("Arial odometry requires valid scale factors, timing and frames");
    }
    odom_ = create_publisher<nav_msgs::msg::Odometry>("odom", 10);
    if (declare_parameter("publish_tf", true)) {
      tf_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
    }
    position_sub_ = create_subscription<interfaces::msg::ArialPosition>(
      "arial/position", 10, [this](const interfaces::msg::ArialPosition & value) {
        position_ = {value, now()};
        publish_pair();
      });
    yaw_sub_ = create_subscription<interfaces::msg::ArialYawPitch>(
      "arial/yaw_pitch", 10, [this](const interfaces::msg::ArialYawPitch & value) {
        const double yaw = value.yaw * yaw_scale_ + yaw_offset_;
        if (std::isfinite(yaw)) {
          yaw_ = {std::remainder(yaw, two_pi), now()};
          publish_pair();
        }
      });
  }

private:
  template<typename T>
  struct Sample
  {
    T value;
    rclcpp::Time stamp;
  };

  struct Pose
  {
    double x;
    double y;
    double yaw;
    rclcpp::Time stamp;
  };

  void publish_pair()
  {
    if (!position_ || !yaw_) {
      return;
    }
    const auto skew = (position_->stamp - yaw_->stamp).seconds();
    if (skew < -max_age_) {
      position_.reset();
      return;
    }
    if (skew > max_age_) {
      yaw_.reset();
      return;
    }

    if (!origin_) {
      origin_ = position_->value;
    }
    const Pose pose{
      (static_cast<double>(position_->value.x) - origin_->x) * x_scale_,
      (static_cast<double>(position_->value.y) - origin_->y) * y_scale_,
      yaw_->value, position_->stamp};
    position_.reset();
    yaw_.reset();
    publish_odometry(pose);
  }

  void publish_odometry(const Pose & pose)
  {
    if (!std::isfinite(pose.x) || !std::isfinite(pose.y)) {
      return;
    }

    nav_msgs::msg::Odometry message;
    message.header.stamp = pose.stamp;
    message.header.frame_id = odom_frame_;
    message.child_frame_id = base_frame_;
    message.pose.pose.position.x = pose.x;
    message.pose.pose.position.y = pose.y;
    message.pose.pose.orientation.z = std::sin(pose.yaw / 2.0);
    message.pose.pose.orientation.w = std::cos(pose.yaw / 2.0);
    if (previous_) {
      const double dt = (pose.stamp - previous_->stamp).seconds();
      if (dt > 0.0 && dt <= max_age_) {
        const double dx = (pose.x - previous_->x) / dt;
        const double dy = (pose.y - previous_->y) / dt;
        const double c = std::cos(pose.yaw);
        const double s = std::sin(pose.yaw);
        message.twist.twist.linear.x = c * dx + s * dy;
        message.twist.twist.linear.y = -s * dx + c * dy;
        message.twist.twist.angular.z = std::remainder(pose.yaw - previous_->yaw, two_pi) / dt;
      }
    }
    previous_ = pose;
    odom_->publish(message);

    if (tf_) {
      geometry_msgs::msg::TransformStamped transform;
      transform.header = message.header;
      transform.child_frame_id = message.child_frame_id;
      transform.transform.translation.x = pose.x;
      transform.transform.translation.y = pose.y;
      transform.transform.rotation = message.pose.pose.orientation;
      tf_->sendTransform(transform);
    }
  }

  static constexpr double two_pi = 6.283185307179586;
  const double x_scale_;
  const double y_scale_;
  const double yaw_scale_;
  const double yaw_offset_;
  const double max_age_;
  const std::string odom_frame_;
  const std::string base_frame_;
  std::optional<Sample<interfaces::msg::ArialPosition>> position_;
  std::optional<Sample<double>> yaw_;
  std::optional<interfaces::msg::ArialPosition> origin_;
  std::optional<Pose> previous_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_;
  rclcpp::Subscription<interfaces::msg::ArialPosition>::SharedPtr position_sub_;
  rclcpp::Subscription<interfaces::msg::ArialYawPitch>::SharedPtr yaw_sub_;
};
}  // namespace sensor

RCLCPP_COMPONENTS_REGISTER_NODE(sensor::ArialOdometry)
