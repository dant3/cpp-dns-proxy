#pragma once

#include <string>
#include <cstdint>

#include "qname.h"

namespace dns {
    /*
      0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    /                    QNAME                      /
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                    QTYPE                      |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                    QCLASS                     |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    */
    struct question {
        // A domain name represented as a sequence of labels, where each label consists of a length octet followed by that number of octets. The domain name terminates with the zero length octet for the null label of the root.
        std::string qname;
        // A two octet code which specifies the type of the query
        uint16_t qtype;
        // A two octet code that specifies the class of the query
        uint16_t qclass;

        static decoded<question> decode(const byte_array& byte_array);
        static byte_array encode(const question& question);
    };
}
