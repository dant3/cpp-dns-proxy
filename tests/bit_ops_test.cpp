#include <gtest/gtest.h>

#include "bit_ops.h"

TEST(bit_ops, hasBitTest) {
    unsigned char meaningfulByte = 0b00100001;

    ASSERT_EQ(false, hasBit(meaningfulByte, 0));
    ASSERT_EQ(false, hasBit(meaningfulByte, 1));
    ASSERT_EQ(true, hasBit(meaningfulByte, 2));
    ASSERT_EQ(false, hasBit(meaningfulByte, 3));
    ASSERT_EQ(false, hasBit(meaningfulByte, 4));
    ASSERT_EQ(false, hasBit(meaningfulByte, 5));
    ASSERT_EQ(false, hasBit(meaningfulByte, 6));
    ASSERT_EQ(true, hasBit(meaningfulByte, 7));
}

TEST(bit_ops, hasBit0xc) {
    unsigned char byte = 0xc0;
    ASSERT_EQ(true, hasBit(byte, 0));
    ASSERT_EQ(true, hasBit(byte, 1));
}

TEST(bit_ops, testSetBit) {
    unsigned char meaningfulByte = setBitTo(0b00000001, 3, true);

    ASSERT_EQ(false, hasBit(meaningfulByte, 0));
    ASSERT_EQ(false, hasBit(meaningfulByte, 1));
    ASSERT_EQ(false, hasBit(meaningfulByte, 2));
    ASSERT_EQ(true, hasBit(meaningfulByte, 3));
    ASSERT_EQ(false, hasBit(meaningfulByte, 4));
    ASSERT_EQ(false, hasBit(meaningfulByte, 5));
    ASSERT_EQ(false, hasBit(meaningfulByte, 6));
    ASSERT_EQ(true, hasBit(meaningfulByte, 7));
}

TEST(bit_ops, testClearBit) {
    unsigned char meaningfulByte = setBitTo(0b00010101, 7, false);

    ASSERT_EQ(false, hasBit(meaningfulByte, 0));
    ASSERT_EQ(false, hasBit(meaningfulByte, 1));
    ASSERT_EQ(false, hasBit(meaningfulByte, 2));
    ASSERT_EQ(true, hasBit(meaningfulByte, 3));
    ASSERT_EQ(false, hasBit(meaningfulByte, 4));
    ASSERT_EQ(true, hasBit(meaningfulByte, 5));
    ASSERT_EQ(false, hasBit(meaningfulByte, 6));
    ASSERT_EQ(false, hasBit(meaningfulByte, 7));
}

TEST(bit_ops, hasBitArrayTest) {
    std::vector<unsigned char> data = {0b10101010, 0b00001111, 0b11001100}; // Example byte array
    // first bit of the first byte
    ASSERT_EQ(true, hasBit(data, 0));
    // last bit of the first byte
    ASSERT_EQ(false, hasBit(data, 7));
    // first bit of the second byte
    ASSERT_EQ(false, hasBit(data, 8));
    // fourth bit of the second byte
    ASSERT_EQ(false, hasBit(data, 11));
    // fifth bit of the second byte
    ASSERT_EQ(true, hasBit(data, 12));
    // Check an out-of-bounds bit
    ASSERT_EQ(false, hasBit(data, 24));
}

TEST(bit_ops, setBitArrayTest) {
    std::vector<unsigned char> data = {0b10101010, 0b00001111, 0b11001100}; // Example byte array
    // first bit of the first byte must be 1
    ASSERT_EQ(true, hasBit(data, 0));

    setBitTo(data, 0, false);
    ASSERT_EQ(false, hasBit(data, 0));

    // first bit of the second byte must be 0
    ASSERT_EQ(false, hasBit(data, 8));

    setBitTo(data, 8, true);
    ASSERT_EQ(true, hasBit(data, 8));
}
