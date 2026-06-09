cmake_minimum_required(VERSION 3.28)
project(halelluya CXX)

find_package(argparse REQUIRED)

set(CMAKE_CXX_STANDARD 23)

SET(EXPERIMENTAL_LIBRARY "-fexperimental-library")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EXPERIMENTAL_LIBRARY}")

# Make sure to generate compile_commands.json
SET(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE argparse::argparse)
