cmake_minimum_required(VERSION 3.21)
project(lab05 LANGUAGES CXX)

find_package(Threads REQUIRED)
add_executable(lab05 main.cpp)
target_compile_features(lab05 PRIVATE cxx_std_17)
set_target_properties(lab05 PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(lab05 PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(lab05 PRIVATE /utf-8)
endif()
