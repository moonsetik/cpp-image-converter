cmake_minimum_required(VERSION 3.11)
project(ImgConverter CXX)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(../ImgLib ${CMAKE_CURRENT_BINARY_DIR}/ImgLib)

add_executable(imgconv main.cpp)
target_include_directories(imgconv PRIVATE ../ImgLib)
target_link_libraries(imgconv ImgLib)