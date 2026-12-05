#ifndef MAIN__BOARD_SETUP_HPP_
#define MAIN__BOARD_SETUP_HPP_

#include <cstdint>
#include <string>
#include <vector>

#include "rclcpp/parameter_map.hpp"
#include "rclcpp/rclcpp.hpp"

namespace robot_hardware
{
rclcpp::ParameterMap load_board_config(rclcpp::Node & control);
rclcpp::NodeOptions device_options(const rclcpp::ParameterMap & config, const std::string & name);
std::vector<rclcpp::Node::SharedPtr> make_additional_boards(
  const rclcpp::ParameterMap & config, int64_t jupiter_dip, int64_t oberon_dip);
}  // namespace robot_hardware

#endif  // MAIN__BOARD_SETUP_HPP_
