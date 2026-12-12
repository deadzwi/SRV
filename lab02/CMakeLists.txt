cmake_minimum_required(VERSION 3.21)
project(lab02 LANGUAGES CXX)

find_package(Threads REQUIRED)
add_executable(lab02 main.cpp)
target_compile_features(lab02 PRIVATE cxx_std_17)
set_target_properties(lab02 PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(lab02 PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(lab02 PRIVATE /utf-8)
endif()
