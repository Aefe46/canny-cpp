cmake_minimum_required(VERSION 3.16)
project(canny_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Single-config generators default to an unoptimised build; timings need Release.
get_property(is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT is_multi_config AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# The detector itself has no dependencies.
add_library(canny
  src/gaussian.cpp
  src/gradient.cpp
  src/non_maximum_suppression.cpp
  src/hysteresis.cpp
  src/canny.cpp)
target_include_directories(canny PUBLIC include)

enable_testing()
foreach(name image gaussian gradient non_maximum_suppression hysteresis canny)
  add_executable(test_${name} tests/test_${name}.cpp)
  target_link_libraries(test_${name} PRIVATE canny)
  add_test(NAME ${name} COMMAND test_${name})
endforeach()

# OpenCV is only used to read frames, show them and serve as the baseline.
find_package(OpenCV QUIET COMPONENTS core imgproc imgcodecs videoio highgui)
if(OpenCV_FOUND)
  foreach(app live bench)
    add_executable(${app} apps/${app}.cpp)
    target_include_directories(${app} PRIVATE ${OpenCV_INCLUDE_DIRS})
    target_link_libraries(${app} PRIVATE canny ${OpenCV_LIBS})
  endforeach()
else()
  message(STATUS "OpenCV not found: building the library and tests only")
endif()
