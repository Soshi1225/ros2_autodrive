#ifndef NAVIGATION__PLANAR_POSE_HPP_
#define NAVIGATION__PLANAR_POSE_HPP_

#include <cmath>

#include "geometry_msgs/msg/pose.hpp"
#include "navigation_grid.hpp"

namespace robot_navigation
{
struct Pose2
{
  Point position;
  double yaw;
};

using Pose = geometry_msgs::msg::Pose;
using Quaternion = geometry_msgs::msg::Quaternion;

inline double wrap(double yaw)
{
  return std::atan2(std::sin(yaw), std::cos(yaw));
}

inline Point rotate(Point p, double yaw)
{
  return {p.x * std::cos(yaw) - p.y * std::sin(yaw),
    p.x * std::sin(yaw) + p.y * std::cos(yaw)};
}

inline double heading(const Quaternion & q)
{
  return std::atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z));
}

inline Quaternion quaternion(double yaw)
{
  Quaternion q;
  q.z = std::sin(yaw / 2);
  q.w = std::cos(yaw / 2);
  return q;
}

inline Pose2 planar(const Pose & pose)
{
  return {{pose.position.x, pose.position.y}, heading(pose.orientation)};
}

inline bool finite(Pose2 p)
{
  return std::isfinite(p.position.x) && std::isfinite(p.position.y) && std::isfinite(p.yaw);
}

inline Pose2 compose(Pose2 a, Pose2 b)
{
  const Point shift = rotate(b.position, a.yaw);
  return {{a.position.x + shift.x, a.position.y + shift.y}, wrap(a.yaw + b.yaw)};
}

inline Pose2 inverse(Pose2 p)
{
  return {rotate({-p.position.x, -p.position.y}, -p.yaw), -p.yaw};
}
}  // namespace robot_navigation

#endif  // NAVIGATION__PLANAR_POSE_HPP_
