#pragma once

#include <vector>
#include <cstdint>
#include <iterator>
#include <sstream>

#include "binary.h"
#include "bit_ops.h"
#include "decoded.h"

namespace dns {
    struct qname_length {
        uint8_t length;
        uint16_t pointer;

        /* QNAME:
          0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
        +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
        | 1  1|                                  OFFSET |
        +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
        */
        static qname_length decode(std::vector<unsigned char> data);
        static byte_array encode(const qname_length& length);
        static byte_array encode(uint8_t length);
    };

    namespace qname {
        decoded<std::string> decode(std::vector<unsigned char> data);
        byte_array encode(const std::string& name);
    };
}
