#ifndef ROBOT_NAVIGATION__NAVIGATION_GRID_HPP_
#define ROBOT_NAVIGATION__NAVIGATION_GRID_HPP_

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <queue>
#include <utility>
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
  bool reset(const nav_msgs::msg::OccupancyGrid & map, double clearance)
  {
    const auto & info = map.info;
    if (info.width == 0 || info.height == 0 || !std::isfinite(info.resolution) ||
      info.resolution <= 0 || map.data.size() > std::numeric_limits<int>::max() ||
      static_cast<std::size_t>(info.width) * info.height != map.data.size() ||
      !std::isfinite(info.origin.position.x) || !std::isfinite(info.origin.position.y))
    {
      return false;
    }
    width_ = static_cast<int>(info.width);
    height_ = static_cast<int>(info.height);
    resolution_ = info.resolution;
    cells_per_meter_ = 1.0 / resolution_;
    origin_ = {info.origin.position.x, info.origin.position.y};
    occupied_ = map.data;
    inflated_.assign(occupied_.size(), false);
    scan_scores_.assign(occupied_.size(), 0);

    const double radius = clearance + resolution_ * std::sqrt(0.5);
    const double radius_in_cells = radius * cells_per_meter_;
    const double radius_squared = radius_in_cells * radius_in_cells;
    const int cells = static_cast<int>(std::min(
      std::ceil(radius / resolution_), static_cast<double>(std::max(width_, height_))));
    for (int y = 0; y < height_; ++y) {
      for (int x = 0; x < width_; ++x) {
        const int index = y * width_ + x;
        if (std::min({x + 0.5, y + 0.5, width_ - x - 0.5, height_ - y - 0.5}) *
          resolution_ <= clearance)
        {
          inflated_[index] = true;
        }
        if (!blocked(index)) {
          if ((x > 0 && blocked(index - 1)) || (x + 1 < width_ && blocked(index + 1)) ||
            (y > 0 && blocked(index - width_)) || (y + 1 < height_ && blocked(index + width_)))
          {
            scan_scores_[index] = 45;
          }
          continue;
        }
        scan_scores_[index] = 100;
        for (int dy = std::max(-cells, -y); dy <= std::min(cells, height_ - 1 - y); ++dy) {
          for (int dx = std::max(-cells, -x); dx <= std::min(cells, width_ - 1 - x); ++dx) {
            if (static_cast<double>(dx) * dx + static_cast<double>(dy) * dy <= radius_squared) {
              inflated_[(y + dy) * width_ + x + dx] = true;
            }
          }
        }
      }
    }
    return true;
  }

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
  bool blocked(int i) const {return i < 0 || occupied_[i] < 0 || occupied_[i] >= 50;}
  int scan_score(int i) const {return i >= 0 ? scan_scores_[i] : 0;}

  Point center(int i) const
  {
    return {origin_.x + (i % width_ + 0.5) * resolution_,
      origin_.y + (i / width_ + 0.5) * resolution_};
  }

  bool visible(Point a, Point b) const
  {
    if (!free(cell(a)) || !free(cell(b))) {
      return false;
    }
    const int steps = std::max(1, static_cast<int>(
      std::ceil(std::hypot(b.x - a.x, b.y - a.y) / (0.25 * resolution_))));
    int previous = cell(a);
    for (int step = 1; step <= steps; ++step) {
      const double t = static_cast<double>(step) / steps;
      const int current = cell({a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)});
      if (!free(current) ||
        !free(current / width_ * width_ + previous % width_) ||
        !free(previous / width_ * width_ + current % width_))
      {
        return false;
      }
      previous = current;
    }
    return true;
  }

  std::vector<Point> plan(Point start, Point goal) const
  {
    const int first = cell(start);
    const int last = cell(goal);
    if (!free(first) || !free(last)) {
      return {};
    }
    if (visible(start, goal)) {
      return {start, goal};
    }

    using Entry = std::pair<double, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
    std::vector<double> cost(occupied_.size(), std::numeric_limits<double>::infinity());
    std::vector<int> parent(occupied_.size(), -1);
    constexpr double diagonal_cost = 1.4142135623730951;
    const int target_x = last % width_;
    const int target_y = last / width_;
    const auto heuristic = [&](int index) {
        const int dx = std::abs(index % width_ - target_x);
        const int dy = std::abs(index / width_ - target_y);
        return std::max(dx, dy) + (diagonal_cost - 1.0) * std::min(dx, dy);
      };
    cost[first] = 0.0;
    queue.emplace(heuristic(first), first);
    while (!queue.empty()) {
      const auto [priority, index] = queue.top();
      queue.pop();
      if (priority > cost[index] + heuristic(index)) {
        continue;
      }
      if (index == last) {
        break;
      }
      const int x = index % width_;
      const int y = index / width_;
      for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
          if ((dx == 0 && dy == 0) || x + dx < 0 || x + dx >= width_ ||
            y + dy < 0 || y + dy >= height_)
          {
            continue;
          }
          const int next = index + dy * width_ + dx;
          if (!free(next) || !free(index + dx) || !free(index + dy * width_)) {
            continue;
          }
          const double next_cost = cost[index] + (dx != 0 && dy != 0 ? diagonal_cost : 1.0);
          if (next_cost < cost[next]) {
            cost[next] = next_cost;
            parent[next] = index;
            queue.emplace(next_cost + heuristic(next), next);
          }
        }
      }
    }
    if (parent[last] < 0) {
      return {};
    }
    std::vector<Point> raw{goal};
    for (int i = last; i != first; i = parent[i]) {
      raw.push_back(center(i));
    }
    raw.push_back(center(first));
    raw.push_back(start);
    std::reverse(raw.begin(), raw.end());

    std::vector<Point> path{start};
    for (std::size_t i = 0; i + 1 < raw.size();) {
      std::size_t next = i + 1;
      while (next + 1 < raw.size() && visible(raw[i], raw[next + 1])) {
        ++next;
      }
      path.push_back(raw[next]);
      i = next;
    }
    return path;
  }

private:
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
