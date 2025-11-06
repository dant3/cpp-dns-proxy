#include "bit_ops.h"

// all operations are in big endian

bool hasBit(const unsigned char byte, unsigned int bit_index) {
    unsigned char bitmask = 0b10000000 >> bit_index;
    return (byte & bitmask);
}

unsigned char setBitTo(const unsigned char byte, unsigned int bit_index, bool value) {
    bit_index = bit_index % 8;
    unsigned char bitmask = 0b10000000 >> bit_index;
    if (value) {
        return byte | bitmask;
    } else {
        return byte & ~bitmask;
    }
}

bool hasBit(const std::vector<unsigned char>& byte_array, unsigned int global_bit_index) {
    int byte_index = global_bit_index / 8;
    int bit_position_in_byte = global_bit_index % 8;
    if (byte_index >= byte_array.size()) {
        return false;
    }

    unsigned char target_byte = byte_array[byte_index];
    return hasBit(target_byte, bit_position_in_byte);
}

void setBitTo(std::vector<unsigned char>& byte_array, unsigned int global_bit_index, bool value) {
    int byte_index = global_bit_index / 8;
    int bit_position_in_byte = global_bit_index % 8;
    if (byte_index >= byte_array.size()) {
        return;
    }

    byte_array[byte_index] = setBitTo(byte_array[byte_index], bit_position_in_byte, value);
}