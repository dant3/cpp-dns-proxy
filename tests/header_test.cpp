#include <gtest/gtest.h>
#include "header.h"

#include <bit>

#include "string_utils.h"

TEST(header, decode) {
    std::vector<unsigned char> data = binaryString("db42 0100 0001 0000 0000 0000");
    dns::header header = dns::header::decode(data);

    ASSERT_EQ(0xdb42, header.id);
    ASSERT_EQ(false, header.qr);
    ASSERT_EQ(0, header.opcode);
    ASSERT_EQ(false, header.aa);
    ASSERT_EQ(false, header.tc);
    ASSERT_EQ(true, header.rd);
    ASSERT_EQ(false, header.ra);
    ASSERT_EQ(0, header.rcode);
    ASSERT_EQ(1, header.qdcount);
    ASSERT_EQ(0, header.ancount);
    ASSERT_EQ(0, header.nscount);
    ASSERT_EQ(0, header.arcount);
}


TEST(header, encode) {
    std::vector<unsigned char> sample_data = binaryString("db42 0100 0001 0000 0000 0000");
    dns::header header = dns::header::decode(sample_data);

    std::vector<unsigned char> encoded_data = dns::header::encode(header);
    ASSERT_EQ(sample_data, encoded_data);
}
