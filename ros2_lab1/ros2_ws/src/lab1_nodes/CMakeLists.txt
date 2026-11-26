cmake_minimum_required(VERSION 3.20)
project(lab1_nodes)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(lifecycle_msgs REQUIRED)

# Task 1.2: shared library and component registration.
add_library(lab_component SHARED src/component_node.cpp)
target_link_libraries(lab_component PRIVATE
  rclcpp::rclcpp rclcpp_components::component)
rclcpp_components_register_nodes(lab_component "lab1::ComponentNode")
install(TARGETS lab_component
  ARCHIVE DESTINATION lib LIBRARY DESTINATION lib RUNTIME DESTINATION bin)

# Task 1.3: two managed nodes and their supervisor.
add_executable(managed_nodes src/managed_nodes.cpp)
target_link_libraries(managed_nodes PRIVATE
  rclcpp::rclcpp rclcpp_lifecycle::rclcpp_lifecycle)
add_executable(supervisor src/supervisor.cpp)
target_link_libraries(supervisor PRIVATE
  rclcpp::rclcpp lifecycle_msgs::lifecycle_msgs)
install(TARGETS managed_nodes supervisor DESTINATION lib/${PROJECT_NAME})
ament_package()
