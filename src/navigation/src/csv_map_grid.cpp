#include "navigation/csv_map.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace
{
constexpr double kTwoPi = 6.28318530717958647692;

std::size_t grid_cells_for_span(double span, double resolution)
{
  const double cell_count = span / resolution;
  const double nearest_integer = std::round(cell_count);
  return static_cast<std::size_t>(
    std::abs(cell_count - nearest_integer) < 1e-4 ?
    nearest_integer : std::ceil(cell_count));
}
}  // namespace

namespace robot_navigation
{
double CsvMap::point_segment_distance_squared(
  double px, double py, double ax, double ay, double bx, double by)
{
  const double ab_x = bx - ax;
  const double ab_y = by - ay;
  const double length_squared = ab_x * ab_x + ab_y * ab_y;
  const double t = length_squared > 0.0 ?
    std::clamp(((px - ax) * ab_x + (py - ay) * ab_y) / length_squared, 0.0, 1.0) :
    0.0;
  const double dx = px - (ax + t * ab_x);
  const double dy = py - (ay + t * ab_y);
  return dx * dx + dy * dy;
}

bool CsvMap::angle_is_on_arc(double angle, double start, double end)
{
  if (std::abs(end - start) >= kTwoPi - 1e-6) {
    return true;
  }
  const auto normalize_angle = [](double value) {
      value = std::fmod(value, kTwoPi);
      return value < 0.0 ? value + kTwoPi : value;
    };
  angle = normalize_angle(angle);
  start = normalize_angle(start);
  end = normalize_angle(end);
  return start <= end ?
         angle >= start && angle <= end :
         angle >= start || angle <= end;
}

void CsvMap::rasterize()
{
  if (line_segments_.empty() && circles_.empty()) {
    throw std::runtime_error("CSV files contain no map geometry");
  }

  double min_x = std::numeric_limits<double>::max();
  double min_y = std::numeric_limits<double>::max();
  double max_x = std::numeric_limits<double>::lowest();
  double max_y = std::numeric_limits<double>::lowest();
  for (const auto & segment : line_segments_) {
    min_x = std::min({min_x, segment.start_x, segment.end_x});
    min_y = std::min({min_y, segment.start_y, segment.end_y});
    max_x = std::max({max_x, segment.start_x, segment.end_x});
    max_y = std::max({max_y, segment.start_y, segment.end_y});
  }
  for (const auto & circle : circles_) {
    min_x = std::min(min_x, circle.x - circle.radius);
    min_y = std::min(min_y, circle.y - circle.radius);
    max_x = std::max(max_x, circle.x + circle.radius);
    max_y = std::max(max_y, circle.y + circle.radius);
  }

  origin_x_ = min_x;
  origin_y_ = min_y;
  width_ = grid_cells_for_span(max_x - min_x, resolution_);
  height_ = grid_cells_for_span(max_y - min_y, resolution_);
  if (width_ == 0 || height_ == 0) {
    throw std::runtime_error("CSV geometry has no map area");
  }
  data_.assign(width_ * height_, 0);

  const double margin = resolution_ * std::sqrt(0.5);
  for (std::size_t row = 0; row < height_; ++row) {
    const double y = origin_y_ + (static_cast<double>(row) + 0.5) * resolution_;
    for (std::size_t column = 0; column < width_; ++column) {
      const double x = origin_x_ + (static_cast<double>(column) + 0.5) * resolution_;
      if (intersects_geometry(x, y, margin)) {
        data_[row * width_ + column] = 100;
      }
    }
  }

  if (std::count(data_.begin(), data_.end(), 100) == 0) {
    throw std::runtime_error("CSV files produced an empty occupancy map");
  }
}

bool CsvMap::intersects_geometry(double x, double y, double margin) const
{
  for (const auto & segment : line_segments_) {
    if (point_segment_distance_squared(
        x, y, segment.start_x, segment.start_y, segment.end_x, segment.end_y) <= margin * margin)
    {
      return true;
    }
  }
  for (const auto & circle : circles_) {
    const double dx = x - circle.x;
    const double dy = y - circle.y;
    if (!angle_is_on_arc(std::atan2(dy, dx), circle.start_angle, circle.end_angle)) {
      continue;
    }
    const double distance = std::hypot(dx, dy);
    const bool full_circle = std::abs(circle.end_angle - circle.start_angle) >= kTwoPi - 1e-6;
    if (full_circle ? distance <= circle.radius + margin :
      std::abs(distance - circle.radius) <= margin)
    {
      return true;
    }
  }
  return false;
}

bool CsvMap::cell_is_occupied(std::ptrdiff_t x, std::ptrdiff_t y) const
{
  if (x < 0 || y < 0 ||
    x >= static_cast<std::ptrdiff_t>(width_) ||
    y >= static_cast<std::ptrdiff_t>(height_))
  {
    return true;
  }
  return data_[static_cast<std::size_t>(y) * width_ +
    static_cast<std::size_t>(x)] >= 50;
}

bool CsvMap::position_is_free(double x, double y, double robot_radius) const
{
  const auto min_cell_x = static_cast<std::ptrdiff_t>(
    std::floor((x - robot_radius - origin_x_) / resolution_));
  const auto max_cell_x = static_cast<std::ptrdiff_t>(
    std::floor((x + robot_radius - origin_x_) / resolution_));
  const auto min_cell_y = static_cast<std::ptrdiff_t>(
    std::floor((y - robot_radius - origin_y_) / resolution_));
  const auto max_cell_y = static_cast<std::ptrdiff_t>(
    std::floor((y + robot_radius - origin_y_) / resolution_));
  if (min_cell_x < 0 || min_cell_y < 0 ||
    max_cell_x >= static_cast<std::ptrdiff_t>(width_) ||
    max_cell_y >= static_cast<std::ptrdiff_t>(height_))
  {
    return false;
  }

  for (auto cell_y = min_cell_y; cell_y <= max_cell_y; ++cell_y) {
    for (auto cell_x = min_cell_x; cell_x <= max_cell_x; ++cell_x) {
      if (!cell_is_occupied(cell_x, cell_y)) {
        continue;
      }
      const double cell_min_x = origin_x_ + cell_x * resolution_;
      const double cell_min_y = origin_y_ + cell_y * resolution_;
      const double nearest_x = std::clamp(x, cell_min_x, cell_min_x + resolution_);
      const double nearest_y = std::clamp(y, cell_min_y, cell_min_y + resolution_);
      const double dx = x - nearest_x;
      const double dy = y - nearest_y;
      if (dx * dx + dy * dy < robot_radius * robot_radius) {
        return false;
      }
    }
  }
  return true;
}

bool CsvMap::position_is_occupied(double x, double y) const
{
  const auto cell_x = static_cast<std::ptrdiff_t>(
    std::floor((x - origin_x_) / resolution_));
  const auto cell_y = static_cast<std::ptrdiff_t>(
    std::floor((y - origin_y_) / resolution_));
  return cell_is_occupied(cell_x, cell_y);
}

double CsvMap::raycast(
  double origin_x, double origin_y, double direction_x, double direction_y,
  double range_min, double range_max) const
{
  const double step = resolution_ * 0.5;
  for (double distance = range_min; distance <= range_max; distance += step) {
    if (position_is_occupied(
        origin_x + direction_x * distance, origin_y + direction_y * distance))
    {
      return distance;
    }
  }
  return range_max;
}

double CsvMap::resolution() const
{
  return resolution_;
}

double CsvMap::origin_x() const
{
  return origin_x_;
}

double CsvMap::origin_y() const
{
  return origin_y_;
}

std::size_t CsvMap::width() const
{
  return width_;
}

std::size_t CsvMap::height() const
{
  return height_;
}

const std::vector<std::int8_t> & CsvMap::data() const
{
  return data_;
}
}  // namespace robot_navigation
