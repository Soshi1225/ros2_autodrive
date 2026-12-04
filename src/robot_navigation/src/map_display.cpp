#include "robot_navigation/map_display.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>

#include "geometry_msgs/msg/point.hpp"
#include "visualization_msgs/msg/marker.hpp"

namespace robot_navigation
{

MapDisplay::MapDisplay(const rclcpp::NodeOptions & options)
: Node("map_display", options)
{
  const auto latched_qos =
    rclcpp::QoS(rclcpp::KeepLast(1)).transient_local().reliable();

  marker_publisher_ =
    create_publisher<visualization_msgs::msg::MarkerArray>(
    "map_markers", latched_qos);
  map_subscription_ =
    create_subscription<nav_msgs::msg::OccupancyGrid>(
    "map", latched_qos,
    std::bind(&MapDisplay::map_callback, this, std::placeholders::_1));
}

void MapDisplay::map_callback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg)
{
  visualization_msgs::msg::MarkerArray markers;
  visualization_msgs::msg::Marker free_cells;
  free_cells.header = msg->header;
  free_cells.ns = "csv_map";
  free_cells.id = 0;
  free_cells.type = visualization_msgs::msg::Marker::CUBE_LIST;
  free_cells.action = visualization_msgs::msg::Marker::ADD;
  free_cells.pose.position.z = -0.005;
  free_cells.pose.orientation.w = 1.0;
  free_cells.scale.x = msg->info.resolution;
  free_cells.scale.y = msg->info.resolution;
  free_cells.scale.z = 0.01;
  free_cells.color.r = 0.85F;
  free_cells.color.g = 0.85F;
  free_cells.color.b = 0.85F;
  free_cells.color.a = 1.0F;

  visualization_msgs::msg::Marker occupied_cells = free_cells;
  occupied_cells.id = 1;
  occupied_cells.color.r = 0.12F;
  occupied_cells.color.g = 0.12F;
  occupied_cells.color.b = 0.12F;

  for (std::size_t y = 0; y < msg->info.height; ++y) {
    for (std::size_t x = 0; x < msg->info.width; ++x) {
      geometry_msgs::msg::Point point;
      point.x = msg->info.origin.position.x +
        (static_cast<double>(x) + 0.5) * msg->info.resolution;
      point.y = msg->info.origin.position.y +
        (static_cast<double>(y) + 0.5) * msg->info.resolution;
      if (msg->data[y * msg->info.width + x] >= 50) {
        occupied_cells.points.push_back(point);
      } else {
        free_cells.points.push_back(point);
      }
    }
  }

  markers.markers.push_back(std::move(free_cells));
  markers.markers.push_back(std::move(occupied_cells));
  marker_publisher_->publish(markers);
}

}  // namespace robot_navigation

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(robot_navigation::MapDisplay)