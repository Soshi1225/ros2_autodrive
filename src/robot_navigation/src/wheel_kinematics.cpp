#include "robot_navigation/wheel_kinematics.hpp"

#include <algorithm>
#include <cmath>
#include <functional>

#include "robot_navigation/robot_model.hpp"

namespace
{
constexpr double kTwoPi = 6.28318530717958647692;
}  // namespace

namespace robot_navigation
{

WheelKinematics::WheelKinematics(const rclcpp::NodeOptions & options)
: Node("wheel_kinematics", options),
  last_update_(steady_clock::now())
{
  joint_state_publisher_ =
    create_publisher<sensor_msgs::msg::JointState>("joint_states", 10);
  cmd_vel_subscription_ =
    create_subscription<geometry_msgs::msg::Twist>(
    "cmd_vel", 10,
    std::bind(&WheelKinematics::cmd_vel_callback, this, std::placeholders::_1));
  model_subscription_ = create_subscription<std_msgs::msg::String>(
    "robot_description", rclcpp::QoS(1).transient_local(),
    [this](const std_msgs::msg::String & description) {
      urdf::Model model;
      if (!model.initString(description.data)) {
        return;
      }
      std::vector<urdf::LinkSharedPtr> links;
      model.getLinks(links);
      std::vector<WheelState> joints;
      for (const auto & link : links) {
        const auto joint = link->parent_joint;
        if (!joint || joint->mimic ||
          (joint->type != urdf::Joint::CONTINUOUS && joint->type != urdf::Joint::REVOLUTE &&
          joint->type != urdf::Joint::PRISMATIC))
        {
          continue;
        }
        WheelState state{joint->name};
        if (joint->limits && joint->type != urdf::Joint::CONTINUOUS) {
          state.position = std::clamp(0.0, joint->limits->lower, joint->limits->upper);
        }
        if (joint->type == urdf::Joint::CONTINUOUS) {
          const auto pose = from_base(link, false);
          for (const auto & collision : link->collision_array) {
            if (!pose || collision->name != "wheel" || !collision->geometry ||
              collision->geometry->type != urdf::Geometry::CYLINDER)
            {
              continue;
            }
            const auto & cylinder = static_cast<const urdf::Cylinder &>(*collision->geometry);
            const auto axis = pose->rotation * joint->axis;
            const double length = std::hypot(axis.x, axis.y);
            if (std::isfinite(cylinder.radius) && cylinder.radius > 0.0 &&
              length > 0.0 && std::abs(axis.z) < 1e-4)
            {
              state.x = pose->position.x;
              state.y = pose->position.y;
              state.axis_x = axis.x / length;
              state.axis_y = axis.y / length;
              state.radius = cylinder.radius;
            }
          }
        }
        joints.push_back(std::move(state));
      }
      wheels_ = std::move(joints);
    });
  timer_ = create_wall_timer(
    std::chrono::milliseconds(33),
    std::bind(&WheelKinematics::timer_callback, this));
}

void WheelKinematics::cmd_vel_callback(
  const geometry_msgs::msg::Twist::SharedPtr message)
{
  cmd_vel_ = *message;
  last_command_time_ = steady_clock::now();
}

void WheelKinematics::timer_callback()
{
  const auto now = steady_clock::now();
  const double elapsed =
    std::chrono::duration<double>(now - last_update_).count();
  const double dt = std::min(elapsed, 0.1);
  last_update_ = now;

  geometry_msgs::msg::Twist velocity;
  if (std::chrono::duration<double>(now - last_command_time_).count() <= 0.5) {
    velocity = cmd_vel_;
  }
  update(velocity, dt);

  sensor_msgs::msg::JointState joint_state;
  joint_state.header.stamp = get_clock()->now();
  for (const auto & wheel : wheels_) {
    joint_state.name.emplace_back(wheel.joint_name);
    joint_state.position.emplace_back(wheel.position);
    joint_state.velocity.emplace_back(wheel.velocity);
  }
  joint_state_publisher_->publish(joint_state);
}

void WheelKinematics::update(
  const geometry_msgs::msg::Twist & velocity, double dt)
{
  for (auto & wheel : wheels_) {
    if (wheel.radius <= 0.0) {
      continue;
    }
    const double velocity_x = velocity.linear.x - velocity.angular.z * wheel.y;
    const double velocity_y = velocity.linear.y + velocity.angular.z * wheel.x;
    wheel.velocity = (velocity_x * wheel.axis_y - velocity_y * wheel.axis_x) / wheel.radius;
    wheel.position = std::remainder(
      wheel.position + wheel.velocity * dt, kTwoPi);
  }
}

const std::vector<WheelState> & WheelKinematics::wheels() const
{
  return wheels_;
}

}  // namespace robot_navigation

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(robot_navigation::WheelKinematics)
