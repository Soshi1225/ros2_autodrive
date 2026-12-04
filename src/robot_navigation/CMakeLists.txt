cmake_minimum_required(VERSION 3.8)
project(robot_navigation)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(urdf REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(std_srvs REQUIRED)
find_package(visualization_msgs REQUIRED)

add_executable(navigation_node src/navigation_node.cpp)
target_include_directories(navigation_node PRIVATE include)
target_compile_features(navigation_node PRIVATE cxx_std_17)
ament_target_dependencies(navigation_node geometry_msgs nav_msgs rclcpp sensor_msgs std_msgs std_srvs tf2 tf2_ros urdf)
install(TARGETS navigation_node DESTINATION lib/${PROJECT_NAME})

add_library(${PROJECT_NAME}_components SHARED
  src/csv_map.cpp
  src/map_display.cpp
  src/wheel_kinematics.cpp
)

target_include_directories(${PROJECT_NAME}_components PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

ament_target_dependencies(${PROJECT_NAME}_components
  ament_index_cpp
  geometry_msgs
  nav_msgs
  rclcpp
  rclcpp_components
  std_msgs
  urdf
  sensor_msgs
  tf2_ros
  visualization_msgs
)

# 3. 各クラスを ROS 2 Component として登録
rclcpp_components_register_node(${PROJECT_NAME}_components
  PLUGIN "robot_navigation::CsvMap"
  EXECUTABLE csv_map_node
)
rclcpp_components_register_node(${PROJECT_NAME}_components
  PLUGIN "robot_navigation::MapDisplay"
  EXECUTABLE map_display_node
)
rclcpp_components_register_node(${PROJECT_NAME}_components
  PLUGIN "robot_navigation::WheelKinematics"
  EXECUTABLE wheel_kinematics_node
)

install(TARGETS ${PROJECT_NAME}_components
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY
  config
  launch
  DESTINATION share/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)



ament_export_include_directories(include)
ament_export_libraries(${PROJECT_NAME}_components)
ament_package()
