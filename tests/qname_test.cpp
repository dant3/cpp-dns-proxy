#include <gtest/gtest.h>

#include "qname.h"
#include "string_utils.h"

TEST(qname_length, decode) {
    std::vector<unsigned char> data = binaryString("03");
    dns::qname_length length = dns::qname_length::decode(data);

    ASSERT_EQ(0, length.pointer);
    ASSERT_EQ(3, length.length);
}

TEST(qname_length, encode) {
    std::vector<unsigned char> sample_data = binaryString("03");
    dns::qname_length length = dns::qname_length::decode(sample_data);
    std::vector<unsigned char> encoded = dns::qname_length::encode(length);

    ASSERT_EQ(sample_data, encoded);
}

TEST(qname, decode) {
    std::vector<unsigned char> data = binaryString(R"(
    0377 7777 0c6e 6f72 7468 6561 7374
    6572 6e03 6564 7500
    )");
    dns::decoded<std::string> qname = dns::qname::decode(data);

    ASSERT_EQ(22, qname.offset);
    ASSERT_EQ("www.northeastern.edu", qname.data);
    ASSERT_EQ(data.size(), qname.offset);
}

TEST(qname, encode) {
    std::vector<unsigned char> data = binaryString(R"(
    0377 7777 0c6e 6f72 7468 6561 7374
    6572 6e03 6564 7500
    )");
    dns::decoded<std::string> qname = dns::qname::decode(data);
    std::vector<unsigned char> encoded_data = dns::qname::encode(qname.data);

    ASSERT_EQ(data.size(), encoded_data.size());
    ASSERT_EQ(data, encoded_data);
}

TEST(qname, encode_custom_name) {
    std::string sample_name = "www.test.north.east.edu";
    std::vector<unsigned char> encoded_name = dns::qname::encode(sample_name);
    ASSERT_EQ(25, encoded_name.size());

    dns::decoded<std::string> qname = dns::qname::decode(encoded_name);
    ASSERT_EQ(25, qname.offset);
    ASSERT_EQ(sample_name, qname.data);
}