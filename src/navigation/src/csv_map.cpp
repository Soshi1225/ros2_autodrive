#include "navigation/csv_map.hpp"
#include "ament_index_cpp/get_package_share_directory.hpp"
#include "rclcpp_components/register_node_macro.hpp"

#include <cmath>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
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

template<typename ReadRow>
void read_geometry_csv(
  const std::string & path, const std::vector<std::string> & columns,
  const char * geometry, ReadRow read_row)
{
  if (path.empty()) {
    return;
  }
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error(std::string("Unable to open ") + geometry + " CSV: " + path);
  }
  validate_csv_header(file, columns, path);

  std::string line;
  for (std::size_t line_number = 2; std::getline(file, line); ++line_number) {
    line = trim(line);
    if (!line.empty() && line.front() != '#') {
      read_row(parse_csv_numbers(line, columns.size(), path, line_number), line_number);
    }
  }
  if (file.bad()) {
    throw std::runtime_error(std::string("Failed while reading ") + geometry + " CSV: " + path);
  }
}

}  // namespace

namespace robot_navigation
{
CsvMap::CsvMap(const rclcpp::NodeOptions & options)
: Node("csv_map", options)
{
  const auto package_share = ament_index_cpp::get_package_share_directory("config");
  const auto line_segments_path = declare_parameter<std::string>(
    "line_segments_path", package_share + "/config/map/line_segments.csv");
  const auto circles_path = declare_parameter<std::string>(
    "circles_path", package_share + "/config/map/circles.csv");
  resolution_ = declare_parameter<double>("resolution", 0.05);
  load_map(line_segments_path, circles_path);
  map_publisher_ = create_publisher<nav_msgs::msg::OccupancyGrid>(
    "map", rclcpp::QoS(1).transient_local().reliable());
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
  load_map(line_segments_path, circles_path);
}

void CsvMap::load_map(const std::string & line_segments_path, const std::string & circles_path)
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
  read_geometry_csv(
    path, {"start_x", "start_y", "start_z", "end_x", "end_y", "end_z"}, "line-segment",
    [&](const std::vector<double> & values, std::size_t line_number) {
      if (values[0] == values[3] && values[1] == values[4]) {
        throw std::runtime_error(
                path + ":" + std::to_string(line_number) + " segment has zero length");
      }
      line_segments_.push_back({values[0], values[1], values[3], values[4]});
    });
}

void CsvMap::load_circles(const std::string & path)
{
  read_geometry_csv(
    path, {"center_x", "center_y", "center_z", "radius", "start_angle", "end_angle"}, "circle",
    [&](const std::vector<double> & values, std::size_t line_number) {
      if (values[3] <= 0.0) {
        throw std::runtime_error(
                path + ":" + std::to_string(line_number) + " radius must be positive");
      }
      circles_.push_back({values[0], values[1], values[3], values[4], values[5]});
    });
}

}  // namespace robot_navigation
RCLCPP_COMPONENTS_REGISTER_NODE(robot_navigation::CsvMap)
