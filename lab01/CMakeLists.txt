cmake_minimum_required(VERSION 3.21)
project(lab01 LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(lab01 main.cpp)
add_executable(factorial_benchmark main.cpp)
add_executable(thread_benchmark main.cpp)
target_compile_definitions(factorial_benchmark PRIVATE LAB01_PART=2)
target_compile_definitions(thread_benchmark PRIVATE LAB01_PART=3)

foreach(target IN ITEMS lab01 factorial_benchmark thread_benchmark)
    target_link_libraries(${target} PRIVATE Threads::Threads)
    target_compile_features(${target} PRIVATE cxx_std_17)
    set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8)
    endif()
endforeach()
