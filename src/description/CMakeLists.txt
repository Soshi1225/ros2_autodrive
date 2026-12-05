cmake_minimum_required(VERSION 3.8)
project(description)

find_package(ament_cmake REQUIRED)

# meshes, launch フォルダをインストール先にコピー
install(DIRECTORY
  meshes
  launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()