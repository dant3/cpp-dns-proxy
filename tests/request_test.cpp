#include <gtest/gtest.h>

#include "header.h"

#include "request.h"
#include "string_utils.h"

TEST(request, decode) {
    std::vector<unsigned char> data = binaryString(R"(
    db42 0100 0001 0000 0000 0000 0377 7777
    0c6e 6f72 7468 6561 7374 6572 6e03 6564
    7500 0001 0001)");
    dns::request request = dns::request::decode(data);

    ASSERT_EQ(0xdb42, request.header.id);
    ASSERT_EQ(false, request.header.qr);
    ASSERT_EQ(0, request.header.opcode);
    ASSERT_EQ(false, request.header.aa);
    ASSERT_EQ(false, request.header.tc);
    ASSERT_EQ(true, request.header.rd);
    ASSERT_EQ(false, request.header.ra);
    ASSERT_EQ(0, request.header.rcode);
    ASSERT_EQ(1, request.header.qdcount);
    ASSERT_EQ(0, request.header.ancount);
    ASSERT_EQ(0, request.header.nscount);
    ASSERT_EQ(0, request.header.arcount);

    ASSERT_EQ("www.northeastern.edu", request.question.qname);
    ASSERT_EQ(0x0001, request.question.qtype);
    ASSERT_EQ(0x0001, request.question.qclass);

}
