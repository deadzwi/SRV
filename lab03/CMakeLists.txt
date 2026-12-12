cmake_minimum_required(VERSION 3.21)
project(lab03 LANGUAGES CXX)

find_package(Threads REQUIRED)
add_executable(lab03 main.cpp)
target_compile_features(lab03 PRIVATE cxx_std_17)
set_target_properties(lab03 PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(lab03 PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(lab03 PRIVATE /utf-8)
endif()
