find_package(spdlog REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS asio)

add_library(
        dns
        STATIC
        DnsServer.cpp
        bit_ops.cpp
        binary.cpp
        binary.h
        qname.cpp
        header.cpp
        question.cpp
        answer.cpp
        decoded.h
        response.cpp
)

target_link_libraries(dns PRIVATE Boost::headers spdlog::spdlog)
target_include_directories(dns INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
