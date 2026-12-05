cmake_minimum_required(VERSION 3.8)
project(interfaces)

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/ArialPosition.msg"
  "msg/ArialYawPitch.msg"
  "msg/CanFrame.msg"
  "msg/JupiterCommand.msg"
  "msg/JupiterConfiguration.msg"
  "msg/JupiterFeedback.msg"
  "msg/OberonEncoders.msg"
  "msg/PowerBoardFeedback.msg"
)
ament_export_dependencies(rosidl_default_runtime)
ament_package()
