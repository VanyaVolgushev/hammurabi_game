cmake_minimum_required(VERSION 3.14)
project(hamurabi_proj LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build type по умолчанию (если не задан)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_FLAGS "-O0 -g")

file(GLOB SRC_FILES src/*.cpp src/*.h)

add_executable(hamurabi ${SRC_FILES})
