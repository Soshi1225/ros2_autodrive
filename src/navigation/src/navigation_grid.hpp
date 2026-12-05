#ifndef ROBOT_NAVIGATION__NAVIGATION_GRID_HPP_
#define ROBOT_NAVIGATION__NAVIGATION_GRID_HPP_

#include <cstdint>
#include <vector>

#include "nav_msgs/msg/occupancy_grid.hpp"

namespace robot_navigation
{
struct Point
{
  double x;
  double y;
};

class NavigationGrid
{
public:
  bool reset(const nav_msgs::msg::OccupancyGrid & map, double clearance);

  int cell(Point p) const
  {
    const double x = (p.x - origin_.x) * cells_per_meter_;
    const double y = (p.y - origin_.y) * cells_per_meter_;
    if (!(x >= 0 && x < width_ && y >= 0 && y < height_)) {
      return -1;
    }
    return static_cast<int>(y) * width_ + static_cast<int>(x);
  }

  bool free(int i) const {return i >= 0 && !inflated_[i];}
  int scan_score(int i) const {return i >= 0 ? scan_scores_[i] : 0;}

  bool visible(Point a, Point b) const;

  std::vector<Point> plan(Point start, Point goal) const;

private:
  bool blocked(int i) const {return i < 0 || occupied_[i] < 0 || occupied_[i] >= 50;}
  Point center(int i) const;
  std::vector<Point> simplify_path(Point start, Point goal, const std::vector<int> & parent) const;

  int width_{0};
  int height_{0};
  double resolution_{1.0};
  double cells_per_meter_{1.0};
  Point origin_{};
  std::vector<int8_t> occupied_;
  std::vector<uint8_t> scan_scores_;
  std::vector<bool> inflated_;
};
}  // namespace robot_navigation
#endif  // ROBOT_NAVIGATION__NAVIGATION_GRID_HPP_
