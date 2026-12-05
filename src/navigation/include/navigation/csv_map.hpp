#ifndef ROBOT_AUTO__CSV_MAP_HPP_
#define ROBOT_AUTO__CSV_MAP_HPP_

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "rclcpp/rclcpp.hpp"

namespace robot_navigation
{

class CsvMap : public rclcpp::Node
{
public:
  explicit CsvMap(const rclcpp::NodeOptions & options);
  CsvMap(
    const std::string & line_segments_path,
    const std::string & circles_path,
    double resolution);

  double resolution() const;
  double origin_x() const;
  double origin_y() const;
  std::size_t width() const;
  std::size_t height() const;
  const std::vector<std::int8_t> & data() const;

  bool position_is_free(double x, double y, double robot_radius) const;
  bool position_is_occupied(double x, double y) const;
  double raycast(
    double origin_x, double origin_y, double direction_x, double direction_y,
    double range_min, double range_max) const;

private:
  struct LineSegment
  {
    double start_x;
    double start_y;
    double end_x;
    double end_y;
  };

  struct Circle
  {
    double x;
    double y;
    double radius;
    double start_angle;
    double end_angle;
  };

  void load_map(const std::string & line_segments_path, const std::string & circles_path);
  void load_line_segments(const std::string & path);
  void load_circles(const std::string & path);
  void rasterize();
  bool intersects_geometry(double x, double y, double margin) const;
  bool cell_is_occupied(std::ptrdiff_t x, std::ptrdiff_t y) const;

  static double point_segment_distance_squared(
    double px, double py, double ax, double ay, double bx, double by);
  static bool angle_is_on_arc(double angle, double start, double end);

  double resolution_;
  double origin_x_{0.0};
  double origin_y_{0.0};
  std::size_t width_{0};
  std::size_t height_{0};
  std::vector<LineSegment> line_segments_;
  std::vector<Circle> circles_;
  std::vector<std::int8_t> data_;

  void publish_map();
  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr map_publisher_;
};

}  // namespace robot_navigation

#endif  // ROBOT_NAVIGATION__CSV_MAP_HPP_
