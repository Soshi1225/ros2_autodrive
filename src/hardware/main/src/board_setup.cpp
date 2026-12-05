#include "board_setup.hpp"

#include <regex>
#include <stdexcept>

#include "can/jupiter.hpp"
#include "can/oberon.hpp"

namespace robot_hardware
{
rclcpp::ParameterMap load_board_config(rclcpp::Node & control)
{
  const auto path = control.declare_parameter<std::string>("hardware_config", "");
  return path.empty() ? rclcpp::ParameterMap{} : rclcpp::parameter_map_from_yaml_file(path);
}

rclcpp::NodeOptions device_options(
  const rclcpp::ParameterMap & config, const std::string & name)
{
  return rclcpp::NodeOptions()
         .use_global_arguments(false)
         .use_intra_process_comms(true)
         .parameter_overrides(rclcpp::parameters_from_map(config, name.c_str()));
}

std::vector<rclcpp::Node::SharedPtr> make_additional_boards(
  const rclcpp::ParameterMap & config, int64_t jupiter_dip, int64_t oberon_dip)
{
  std::vector<rclcpp::Node::SharedPtr> boards;
  const std::regex board_name(R"((/dip_(0|[1-9][0-9]*))/(jupiter|oberon))");
  for (const auto & entry : config) {
    const auto & name = entry.first;
    std::smatch match;
    if (!std::regex_match(name, match, board_name)) {
      continue;
    }

    const auto dip = std::stoll(match[2].str());
    const bool is_jupiter = match[3] == "jupiter";
    const auto primary = is_jupiter ? jupiter_dip : oberon_dip;
    if (dip == primary) {
      throw std::invalid_argument(name + " duplicates the primary board DIP");
    }

    auto options = device_options(config, name);
    for (const auto & parameter : options.parameter_overrides()) {
      if (parameter.get_name() == "dip" && parameter.as_int() != dip) {
        throw std::invalid_argument(name + " has a dip parameter that differs from its namespace");
      }
    }
    options.append_parameter_override("dip", static_cast<int64_t>(dip));
    options.arguments({
      "--ros-args", "-r", "__ns:=" + match[1].str(),
      "-r", "can/receive:=/can/receive", "-r", "can/transmit:=/can/transmit"});
    if (is_jupiter) {
      boards.push_back(std::make_shared<Jupiter>(options));
    } else {
      boards.push_back(std::make_shared<Oberon>(options));
    }
  }
  return boards;
}
}  // namespace robot_hardware
