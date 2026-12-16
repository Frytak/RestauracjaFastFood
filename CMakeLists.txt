cmake_minimum_required(VERSION 3.16)

project(
  restaurant
  VERSION 0.1.0
  DESCRIPTION "Process and thread-based fast food restaurant simulation"
  LANGUAGES CXX)

# C++17, because the project has to build on torus.uck.pk.edu.pl as well.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Each program gets its own add_executable here. Shared code from src/common/
# becomes a static library linked into all of them.
add_library(common STATIC src/common/log.cpp src/common/time.cpp)
target_include_directories(common PUBLIC include)
target_compile_options(common PRIVATE -Wall -Wextra -Wpedantic)

add_executable(manager src/manager.cpp)
target_link_libraries(manager PRIVATE common)
target_compile_options(manager PRIVATE -Wall -Wextra -Wpedantic)

add_executable(logger src/logger.cpp)
target_compile_options(logger PRIVATE -Wall -Wextra -Wpedantic)

install(TARGETS manager logger RUNTIME DESTINATION bin)
