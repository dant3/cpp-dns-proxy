cmake_minimum_required(VERSION 3.15)
project(dnsproxy)

include(CTest)
include(GoogleTest)

enable_testing()

add_definitions("-std=c++23")

add_subdirectory(main)
add_subdirectory(dns)
add_subdirectory(tests)