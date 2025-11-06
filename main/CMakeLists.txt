find_package(spdlog REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS thread filesystem system program_options asio date_time)
find_package(Threads REQUIRED)

add_executable(
        dnsserver
        main.cpp
)

target_link_libraries(dnsserver PRIVATE Boost::headers spdlog::spdlog)
target_include_directories(dnsserver INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
