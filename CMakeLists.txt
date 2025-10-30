cmake_minimum_required(VERSION 3.12)
project(YOLODetector CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(yolodetector main.cpp)
target_link_libraries(yolodetector ${OpenCV_LIBS})