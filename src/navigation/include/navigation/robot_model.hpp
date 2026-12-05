#ifndef ROBOT_NAVIGATION__ROBOT_MODEL_HPP_
#define ROBOT_NAVIGATION__ROBOT_MODEL_HPP_

#include <cmath>
#include <optional>
#include <vector>

#include "urdf/model.h"

namespace robot_navigation
{
// Return the zero-position transform from base_link to a descendant link.
inline std::optional<urdf::Pose> from_base(urdf::LinkConstSharedPtr link, bool fixed_only)
{
  std::vector<urdf::Pose> chain;
  while (link && link->name != "base_link") {
    const auto joint = link->parent_joint;
    if (!joint || (fixed_only && joint->type != urdf::Joint::FIXED)) {
      return std::nullopt;
    }
    chain.push_back(joint->parent_to_joint_origin_transform);
    link = link->getParent();
  }
  if (!link) {
    return std::nullopt;
  }
  urdf::Pose result;
  for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
    result.position = result.position + result.rotation * it->position;
    result.rotation = result.rotation * it->rotation;
  }
  return result;
}

inline std::optional<double> footprint_radius(const urdf::Model & model)
{
  const auto base = model.getLink("base_link");
  if (base) {
    for (const auto & collision : base->collision_array) {
      if (collision->name == "footprint" && collision->geometry &&
        collision->geometry->type == urdf::Geometry::CYLINDER)
      {
        const auto & cylinder = static_cast<const urdf::Cylinder &>(*collision->geometry);
        if (std::isfinite(cylinder.radius) && cylinder.radius > 0.0) {
          return cylinder.radius;
        }
      }
    }
  }
  return std::nullopt;
}
}  // namespace robot_navigation
#endif  // ROBOT_NAVIGATION__ROBOT_MODEL_HPP_
