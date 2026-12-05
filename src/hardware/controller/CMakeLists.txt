cmake_minimum_required(VERSION 3.8)
project(controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)

add_library(joy_to_twist_component SHARED src/joy_to_twist.cpp)
target_compile_features(joy_to_twist_component PRIVATE cxx_std_17)
ament_target_dependencies(joy_to_twist_component
  geometry_msgs rclcpp rclcpp_components sensor_msgs
)
rclcpp_components_register_node(joy_to_twist_component
  PLUGIN "joy_to_twist::joy_to_twist"
  EXECUTABLE joy_to_twist
)

add_library(velocity_selector_component SHARED src/velocity_selector.cpp)
target_compile_features(velocity_selector_component PRIVATE cxx_std_17)
ament_target_dependencies(velocity_selector_component
  geometry_msgs rclcpp rclcpp_components std_srvs tf2 tf2_ros
)
rclcpp_components_register_node(velocity_selector_component
  PLUGIN "robot_controller::VelocitySelector"
  EXECUTABLE velocity_selector
)

install(TARGETS joy_to_twist_component velocity_selector_component LIBRARY DESTINATION lib)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
