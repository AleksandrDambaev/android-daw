cmake_minimum_required(VERSION 3.22.1)
project(daw_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(oboe REQUIRED CONFIG)

add_library(daw_engine SHARED
    jni_bridge.cpp
    engine/oboe_engine.cpp
)

target_include_directories(daw_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(daw_engine PRIVATE oboe::oboe log)
