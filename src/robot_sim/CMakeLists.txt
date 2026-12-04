cmake_minimum_required(VERSION 3.8)
project(robot_sim)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(urdf REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(robot_navigation REQUIRED)

add_library(rviz_base_sim_component SHARED src/rviz_base_sim.cpp)

# ← ここのターゲット名を add_library と揃える
ament_target_dependencies(rviz_base_sim_component
  ament_index_cpp
  geometry_msgs
  nav_msgs
  rclcpp
  rclcpp_components
  std_msgs
  urdf
  sensor_msgs
  tf2_ros
  robot_navigation
)

rclcpp_components_register_nodes(rviz_base_sim_component
  PLUGIN "RvizBaseSim"
  EXECUTABLE rviz_base_sim_node
)

install(TARGETS rviz_base_sim_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()