cmake_minimum_required(VERSION 3.22)
project(circuit_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CIRCUIT_SIM_BUILD_TESTS "Build tests" ON)

add_subdirectory(src)
add_subdirectory(apps)

if(CIRCUIT_SIM_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
