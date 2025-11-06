#include <gtest/gtest.h>

#include "request.h"
#include "string_utils.h"

TEST(question, decode) {
    std::vector<unsigned char> data = binaryString(R"(
    0377 7777 0c6e 6f72 7468 6561 7374
    6572 6e03 6564 7500 0001 0001
    )");
    dns::question question = dns::question::decode(data);

    ASSERT_EQ("www.northeastern.edu", question.qname);
    ASSERT_EQ(0x0001, question.qtype);
    ASSERT_EQ(0x0001, question.qclass);
}

TEST(question, encode) {
    std::vector<unsigned char> sample_data = binaryString(R"(
    0377 7777 0c6e 6f72 7468 6561 7374
    6572 6e03 6564 7500 0001 0001
    )");
    dns::question question = dns::question::decode(sample_data);
    std::vector<unsigned char> encoded = dns::question::encode(question);

    ASSERT_EQ(sample_data, encoded);
}
