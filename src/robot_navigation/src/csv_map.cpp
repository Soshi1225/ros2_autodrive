#include "robot_navigation/csv_map.hpp"
#include "ament_index_cpp/get_package_share_directory.hpp"
#include "rclcpp_components/register_node_macro.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
constexpr double kTwoPi = 6.28318530717958647692;
constexpr double kRobotRadiusDefault = 0.22;

std::string trim(std::string value)
{
  const auto first = value.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) {
    return "";
  }
  const auto last = value.find_last_not_of(" \t\r\n");
  return value.substr(first, last - first + 1);
}

std::vector<std::string> split_csv_row(const std::string & line)
{
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto delimiter = line.find(',', start);
    fields.push_back(trim(line.substr(start, delimiter - start)));
    if (delimiter == std::string::npos) {
      break;
    }
    start = delimiter + 1;
  }
  return fields;
}

std::vector<double> parse_csv_numbers(
  const std::string & line, std::size_t expected_fields,
  const std::string & path, std::size_t line_number)
{
  const auto fields = split_csv_row(line);
  if (fields.size() != expected_fields) {
    throw std::runtime_error(
            path + ":" + std::to_string(line_number) +
            " must contain " + std::to_string(expected_fields) + " columns");
  }

  std::vector<double> values;
  values.reserve(fields.size());
  for (const auto & field : fields) {
    std::size_t parsed_characters = 0;
    double value = 0.0;
    try {
      value = std::stod(field, &parsed_characters);
    } catch (const std::invalid_argument &) {
      throw std::runtime_error(
              path + ":" + std::to_string(line_number) +
              " contains a non-numeric value");
    } catch (const std::out_of_range &) {
      throw std::runtime_error(
              path + ":" + std::to_string(line_number) +
              " contains a value outside the supported range");
    }
    if (parsed_characters != field.size() || !std::isfinite(value)) {
      throw std::runtime_error(
              path + ":" + std::to_string(line_number) +
              " contains an invalid numeric value");
    }
    values.push_back(value);
  }
  return values;
}

void validate_csv_header(
  std::ifstream & file, const std::vector<std::string> & expected_fields,
  const std::string & path)
{
  std::string header;
  if (!std::getline(file, header) || split_csv_row(trim(header)) != expected_fields) {
    throw std::runtime_error("Unexpected CSV header in " + path);
  }
}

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
CsvMap::CsvMap(const rclcpp::NodeOptions & options)
: Node("csv_map", options){
  const auto package_share = ament_index_cpp::get_package_share_directory("robot_navigation");
  const auto line_segments_path = declare_parameter<std::string>("line_segments_path", package_share + "/config/map/line_segments.csv");
  const auto circles_path = declare_parameter<std::string>("circles_path", package_share + "/config/map/circles.csv");
  resolution_ = declare_parameter<double>("resolution", 0.05);
	if (!std::isfinite(resolution_) || resolution_ <= 0.0) {
		throw std::runtime_error("Map resolution must be a positive finite value");
	}
	load_line_segments(line_segments_path);
	load_circles(circles_path);
	rasterize();
	map_publisher_ = create_publisher<nav_msgs::msg::OccupancyGrid>("map", rclcpp::QoS(rclcpp::KeepLast(1)).transient_local().reliable());
	publish_map();
}	
CsvMap::CsvMap(
  const std::string & line_segments_path,
  const std::string & circles_path,
  double resolution)
: Node("csv_map_helper",
    rclcpp::NodeOptions()
      .start_parameter_services(false)
      .start_parameter_event_publisher(false)),
  resolution_(resolution)
{
  if (!std::isfinite(resolution_) || resolution_ <= 0.0) {
    throw std::runtime_error("Map resolution must be a positive finite value");
  }
  load_line_segments(line_segments_path);
  load_circles(circles_path);
  rasterize();
}

void CsvMap::publish_map()
{
  nav_msgs::msg::OccupancyGrid map;
  map.header.stamp = get_clock()->now();
  map.header.frame_id = "map";
  map.info.resolution = resolution_;
  map.info.width = width_;
  map.info.height = height_;
  map.info.origin.position.x = origin_x_;
  map.info.origin.position.y = origin_y_;
  map.data = data_;
  map.info.origin.orientation.w = 1.0;
  map_publisher_->publish(map);
}

void CsvMap::load_line_segments(const std::string & path)
{
  if (path.empty()) {
    return;
  }
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("Unable to open line-segment CSV: " + path);
  }
  validate_csv_header(file, {
    "start_x", "start_y", "start_z", "end_x", "end_y", "end_z"}, path);

  std::string line;
  std::size_t line_number = 1;
  while (std::getline(file, line)) {
    ++line_number;
    line = trim(line);
    if (line.empty() || line.front() == '#') {
      continue;
    }
    const auto values = parse_csv_numbers(line, 6, path, line_number);
    if (values[0] == values[3] && values[1] == values[4]) {
      throw std::runtime_error(
              path + ":" + std::to_string(line_number) + " segment has zero length");
    }
    line_segments_.push_back({values[0], values[1], values[3], values[4]});
  }
  if (file.bad()) {
    throw std::runtime_error("Failed while reading line-segment CSV: " + path);
  }
}

void CsvMap::load_circles(const std::string & path)
{
  if (path.empty()) {
    return;
  }
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("Unable to open circle CSV: " + path);
  }
  validate_csv_header(file, {
    "center_x", "center_y", "center_z", "radius", "start_angle", "end_angle"}, path);

  std::string line;
  std::size_t line_number = 1;
  while (std::getline(file, line)) {
    ++line_number;
    line = trim(line);
    if (line.empty() || line.front() == '#') {
      continue;
    }
    const auto values = parse_csv_numbers(line, 6, path, line_number);
    if (values[3] <= 0.0) {
      throw std::runtime_error(
              path + ":" + std::to_string(line_number) + " radius must be positive");
    }
    circles_.push_back({values[0], values[1], values[3], values[4], values[5]});
  }
  if (file.bad()) {
    throw std::runtime_error("Failed while reading circle CSV: " + path);
  }
}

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

  const double cell_margin = resolution_ * std::sqrt(0.5);
  const double cell_margin_squared = cell_margin * cell_margin;
  for (std::size_t y_index = 0; y_index < height_; ++y_index) {
    const double y = origin_y_ + (static_cast<double>(y_index) + 0.5) * resolution_;
    for (std::size_t x_index = 0; x_index < width_; ++x_index) {
      const double x = origin_x_ + (static_cast<double>(x_index) + 0.5) * resolution_;
      bool occupied = false;
      for (const auto & segment : line_segments_) {
        if (point_segment_distance_squared(
            x, y, segment.start_x, segment.start_y, segment.end_x, segment.end_y) <=
          cell_margin_squared)
        {
          occupied = true;
          break;
        }
      }
      if (!occupied) {
        for (const auto & circle : circles_) {
          const double dx = x - circle.x;
          const double dy = y - circle.y;
          const double distance = std::hypot(dx, dy);
          if (angle_is_on_arc(
              std::atan2(dy, dx), circle.start_angle, circle.end_angle) &&
            (std::abs(circle.end_angle - circle.start_angle) >= kTwoPi - 1e-6 ?
            distance <= circle.radius + cell_margin :
            std::abs(distance - circle.radius) <= cell_margin))
          {
            occupied = true;
            break;
          }
        }
      }
      if (occupied) {
        data_[y_index * width_ + x_index] = 100;
      }
    }
  }

  if (std::count(data_.begin(), data_.end(), 100) == 0) {
    throw std::runtime_error("CSV files produced an empty occupancy map");
  }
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
RCLCPP_COMPONENTS_REGISTER_NODE(robot_navigation::CsvMap)