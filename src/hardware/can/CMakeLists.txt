cmake_minimum_required(VERSION 3.8)
project(can)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(interfaces REQUIRED)
find_package(std_msgs REQUIRED)


add_library(canable_component SHARED src/canable.cpp)
target_compile_features(canable_component PRIVATE cxx_std_17)
target_compile_options(canable_component PRIVATE -Wall -Wextra -Wpedantic)
ament_target_dependencies(canable_component rclcpp rclcpp_components interfaces)

rclcpp_components_register_node(canable_component
  PLUGIN "robot_hardware::Canable"
  EXECUTABLE canable_node
)

add_library(device_components SHARED src/arial.cpp src/jupiter.cpp src/oberon.cpp src/power_board.cpp)
target_compile_features(device_components PRIVATE cxx_std_17)
target_compile_options(device_components PRIVATE -Wall -Wextra -Wpedantic)
ament_target_dependencies(device_components rclcpp rclcpp_components interfaces std_msgs)
rclcpp_components_register_nodes(device_components
  "robot_hardware::Arial"
  "robot_hardware::Jupiter"
  "robot_hardware::Oberon"
  "robot_hardware::PowerBoard"
)

install(TARGETS canable_component device_components LIBRARY DESTINATION lib)
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})
ament_package()
