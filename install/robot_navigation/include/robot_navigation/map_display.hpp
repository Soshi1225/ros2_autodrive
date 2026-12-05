#ifndef ROBOT_NAVIGATION__MAP_DISPLAY_HPP_
#define ROBOT_NAVIGATION__MAP_DISPLAY_HPP_

#include "nav_msgs/msg/occupancy_grid.hpp"
#include "rclcpp/rclcpp.hpp"
#include "visualization_msgs/msg/marker_array.hpp"

namespace robot_navigation
{

class MapDisplay : public rclcpp::Node
{
public:
  explicit MapDisplay(const rclcpp::NodeOptions & options);

private:
  void map_callback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg);

  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_subscription_;
  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr marker_publisher_;
};

}  // namespace robot_navigation

#endif  // ROBOT_NAVIGATION__MAP_DISPLAY_HPP_