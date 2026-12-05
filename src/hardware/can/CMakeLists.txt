cmake_minimum_required(VERSION 3.8)
project(can)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(interfaces REQUIRED)
find_package(std_msgs REQUIRED)

add_library(can_devices STATIC
  src/canable.cpp
  src/arial.cpp
  src/jupiter.cpp
  src/oberon.cpp
  src/power_board.cpp
)
target_compile_features(can_devices PUBLIC cxx_std_17)
target_compile_options(can_devices PRIVATE -Wall -Wextra -Wpedantic)
ament_target_dependencies(can_devices rclcpp interfaces std_msgs)

target_include_directories(can_devices PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)
install(TARGETS can_devices EXPORT export_can_devices ARCHIVE DESTINATION lib)
install(DIRECTORY include/ DESTINATION include/${PROJECT_NAME})
ament_export_targets(export_can_devices)
ament_export_dependencies(rclcpp interfaces std_msgs)
ament_package()
