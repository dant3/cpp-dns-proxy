#pragma once
#include <vector>

bool hasBit(const unsigned char byte, unsigned int bit_index);

unsigned char setBitTo(const unsigned char byte, unsigned int bit_index, bool value);

bool hasBit(const std::vector<unsigned char>& byte_array, unsigned int global_bit_index);

void setBitTo(std::vector<unsigned char>& byte_array, unsigned int global_bit_index, bool value);
