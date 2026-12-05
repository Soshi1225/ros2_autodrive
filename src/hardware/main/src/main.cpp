#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "can/arial.hpp"
#include "can/canable.hpp"
#include "can/jupiter.hpp"
#include "can/oberon.hpp"
#include "can/power_board.hpp"
#include "main/main.hpp"
#include "board_setup.hpp"

namespace
{
constexpr double kRadPerSecToRpm = 60.0 / (2.0 * 3.14159265358979323846);

}  // namespace

namespace robot_hardware
{
Main::Main(const rclcpp::NodeOptions & options)
: Node("main", options)
{
  power_button_ = declare_parameter<int64_t>("power_button", 0);
  if (power_button_ < 0) {
    throw std::invalid_argument("power_button must be nonnegative");
  }

  power_board_ = create_publisher<std_msgs::msg::Bool>("power_board/set_power", 10);
  joy_ = create_subscription<sensor_msgs::msg::Joy>(
    "joy", rclcpp::SensorDataQoS(), [this](const sensor_msgs::msg::Joy & joy) {
      update_power(joy);
    });
  init_rpm();
}

void Main::update_power(const sensor_msgs::msg::Joy & joy)
{
  const auto index = static_cast<std::size_t>(power_button_);
  if (index >= joy.buttons.size()) {
    return;
  }
  const bool pressed = joy.buttons[index] != 0;
  if (pressed && !button_pressed_) {
    is_power_ = !is_power_;
    std_msgs::msg::Bool command;
    command.data = is_power_;
    power_board_->publish(command);
  }
  button_pressed_ = pressed;
}

void Main::init_rpm()
{
  rpm_mode_ = declare_parameter<int64_t>("jupiter_rpm_mode", -1);
  const auto joint_names = declare_parameter<std::vector<std::string>>(
    "wheel_joints", {
      "RoboMaster_M3508_P19_Brushless_DC_Gear_Motor_Non_Cable_1__o26_omuni_01_01_1",
      "RoboMaster_M3508_P19_Brushless_DC_Gear_Motor_Non_Cable_4__o26_omuni_01_01_6",
      "RoboMaster_M3508_P19_Brushless_DC_Gear_Motor_Non_Cable_5__o26_omuni_01_01_7",
    });
  const auto command_topics = declare_parameter<std::vector<std::string>>(
    "wheel_command_topics", std::vector<std::string>(wheels_.size(), "jupiter/command"));
  const auto motor_ids = declare_parameter<std::vector<int64_t>>("wheel_motor_ids", {1, 2, 3});
  if (rpm_mode_ < -1 || rpm_mode_ > 3) {
    throw std::invalid_argument("jupiter_rpm_mode must be in [-1, 3]");
  }
  if (joint_names.size() != wheels_.size() || command_topics.size() != wheels_.size() ||
    motor_ids.size() != wheels_.size())
  {
    throw std::invalid_argument("Expected one joint, command topic and motor ID per wheel");
  }
  for (std::size_t i = 0; i < wheels_.size(); ++i) {
    const auto & joint = joint_names[i];
    if (joint.empty() || std::count(joint_names.begin(), joint_names.end(), joint) != 1) {
      throw std::invalid_argument("wheel_joints must contain three distinct, nonempty names");
    }
    if (command_topics[i].empty() || motor_ids[i] < 1 || motor_ids[i] > 8) {
      throw std::invalid_argument(
              "Wheel command topics must be nonempty and motor IDs must be in [1, 8]");
    }
    auto publisher = create_publisher<interfaces::msg::JupiterCommand>(command_topics[i], 10);
    const std::string topic = publisher->get_topic_name();
    for (std::size_t previous = 0; previous < i; ++previous) {
      const auto & wheel = wheels_[previous];
      if (wheel.motor_id == motor_ids[i] && wheel.command->get_topic_name() == topic) {
        throw std::invalid_argument("Each wheel must use a distinct Jupiter topic and motor ID pair");
      }
    }
    wheels_[i] = {joint, static_cast<uint8_t>(motor_ids[i]), std::move(publisher)};
  }

  const auto joint_states_topic = declare_parameter<std::string>("joint_states_topic", "joint_states");
  joint_states_ = create_subscription<sensor_msgs::msg::JointState>(
    joint_states_topic, rclcpp::SensorDataQoS(), [this](const sensor_msgs::msg::JointState & state) {
      send_rpm(state);
    });
  if (rpm_mode_ == -1) {
    RCLCPP_WARN(get_logger(), "Set jupiter_rpm_mode to the firmware's RPM mode to enable motor commands");
  }
}

void Main::send_rpm(const sensor_msgs::msg::JointState & state)
{
  if (!is_power_ || rpm_mode_ < 0 || state.name.size() != state.velocity.size()) {
    return;
  }

  std::array<int16_t, kWheelCount> rpm{};
  for (std::size_t i = 0; i < rpm.size(); ++i) {
    const auto joint = std::find(state.name.begin(), state.name.end(), wheels_[i].joint);
    if (joint == state.name.end()) {
      return;
    }
    const auto velocity = state.velocity[joint - state.name.begin()];
    if (!std::isfinite(velocity)) {
      return;
    }
    rpm[i] = static_cast<int16_t>(std::lround(std::clamp(
      velocity * kRadPerSecToRpm,
      static_cast<double>(std::numeric_limits<int16_t>::min()),
      static_cast<double>(std::numeric_limits<int16_t>::max()))));
  }

  for (std::size_t i = 0; i < rpm.size(); ++i) {
    interfaces::msg::JupiterCommand command;
    command.motor_id = wheels_[i].motor_id;
    command.mode = static_cast<uint8_t>(rpm_mode_);
    command.target_rpm = rpm[i];
    wheels_[i].command->publish(command);
  }
}
}  // namespace robot_hardware

int main(int argc, char * argv[])
{
  using namespace robot_hardware;
  rclcpp::init(argc, argv);
  int result = 0;
  try {
    const auto control = std::make_shared<Main>(
      rclcpp::NodeOptions().use_intra_process_comms(true));
    const auto config = load_board_config(*control);
    const auto canable = std::make_shared<Canable>(device_options(config, "/canable"));
    const auto arial = std::make_shared<Arial>(device_options(config, "/arial"));
    const auto jupiter = std::make_shared<Jupiter>(device_options(config, "/jupiter"));
    const auto oberon = std::make_shared<Oberon>(device_options(config, "/oberon"));
    const auto power_board = std::make_shared<PowerBoard>(device_options(config, "/power_board"));
    const std::array<rclcpp::Node::SharedPtr, 6> devices{
      canable, arial, jupiter, oberon, power_board, control};

    const auto additional_boards = make_additional_boards(
      config, jupiter->get_parameter("dip").as_int(), oberon->get_parameter("dip").as_int());

    rclcpp::executors::SingleThreadedExecutor executor;
    for (const auto & device : devices) {
      executor.add_node(device);
    }
    for (const auto & board : additional_boards) {
      executor.add_node(board);
    }
    executor.spin();
  } catch (const std::exception & error) {
    RCLCPP_ERROR(rclcpp::get_logger("main"), "%s", error.what());
    result = 1;
  }
  rclcpp::shutdown();
  return result;
}
