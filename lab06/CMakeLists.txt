cmake_minimum_required(VERSION 3.21)
project(lab06 LANGUAGES CXX)

find_package(Threads REQUIRED)
add_executable(lab06 main.cpp)
target_compile_features(lab06 PRIVATE cxx_std_20)
set_target_properties(lab06 PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(lab06 PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(lab06 PRIVATE /utf-8)
endif()
