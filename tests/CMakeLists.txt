find_package(gtest REQUIRED)

add_executable(tests
        string_utils.cpp
        bit_ops_test.cpp
        request_test.cpp
        header_test.cpp
        question_test.cpp
        qname_test.cpp
        response_test.cpp
)
include_directories(../dns)
target_link_libraries(tests PUBLIC GTest::gtest_main dns)

gtest_discover_tests(tests)
