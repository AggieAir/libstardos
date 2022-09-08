cmake_minimum_required(VERSION 3.5)
project(libstardos)

# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_python REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclpy REQUIRED)
find_package(stardos_interfaces REQUIRED)
find_package(jsoncpp REQUIRED)

# install python module for this package
ament_python_install_package(${PROJECT_NAME})

include_directories(include/libstardos)

add_library(stardos
        src/node.cpp
        src/pipeline_node.cpp
        src/producer_node.cpp
        src/stardos_states.cpp)

ament_target_dependencies(stardos
        rclcpp
        stardos_interfaces
        jsoncpp)

add_executable(dummy_node
	src/dummy_node.cpp)

target_link_libraries(dummy_node stardos jsoncpp_lib)

ament_export_targets(stardos HAS_LIBRARY_TARGET)
ament_export_dependencies(rclcpp stardos_interfaces)

install(
        DIRECTORY include/
        DESTINATION include
)

install(
        TARGETS stardos
        EXPORT stardos
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin
        INCLUDES DESTINATION include
)

install(TARGETS dummy_node DESTINATION lib/${PROJECT_NAME})

# install python executables
install(PROGRAMS
	${PROJECT_NAME}/stardos_node.py
	DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # uncomment the line when a copyright and license is not present in all source files
  #set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # uncomment the line when this package is not in a git repo
  #set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
