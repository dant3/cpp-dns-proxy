#pragma once

#include <cstdint>
#include <vector>

#include "binary.h"
#include "bit_ops.h"

// See also: https://courses.cs.duke.edu//fall16/compsci356/DNS/DNS-primer.pdf

namespace dns {
    /*
      0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                      ID                       |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |QR|   Opcode  |AA|TC|RD|RA|   Z    |   RCODE   |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                    QDCOUNT                    |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                    ANCOUNT                    |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                    NSCOUNT                    |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    |                    ARCOUNT                    |
    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
    */
    struct header {
        // A 16-bit identifier assigned by the program that generates any kind of query.
        uint16_t id;
        // A one bit field that specifies whether this message is a query (0), or a response (1)
        bool qr;
        // A four bit field that specifies kind of query in this message.
        uint8_t opcode;
        // Authoritative Answer
        bool aa;
        // TrunCation - specifies that this message was truncated
        bool tc;
        // Recursion Desired - this bit directs the name server to pursue the query recursively
        bool rd;
        // RA Recursion Available - this be is set or cleared in a response, and denotes whether recursive query support is available in the name server. Recursive query support is optional
        bool ra;
        // RCODE Response code - this 4 bit field is set as part of responses.
        uint8_t rcode;
        /*
            The values have the following interpretation:
            0 No error condition
            1 Format error - The name server was unable to interpret the query.
            2
            2 Server failure - The name server was unable to process this query due to a problem with
            the name server.
            3 Name Error - Meaningful only for responses from an authoritative name server, this code
            signifies that the domain name referenced in the query does not exist.
            4 Not Implemented - The name server does not support the requested kind of query.
            5 Refused - The name server refuses to perform the specified operation for policy reasons.
        */
        // an unsigned 16-bit integer specifying the number of entries in the question section. You should set this field to 1, indicating you have one question.
        uint16_t qdcount;
        // an unsigned 16-bit integer specifying the number of resource records in the answer section. You should set this field to 0, indicating you are not providing any answers.
        uint16_t ancount;
        // an unsigned 16-bit integer specifying the number of name server resource records in the authority records section. You should set this field to 0, and should ignore any response entries in this section.
        uint16_t nscount;
        // an unsigned 16-bit integer specifying the number of resource records in the additional records section. You should set this field to 0, and should ignore any response entries in this section.
        uint16_t arcount;

        static header decode(std::vector<unsigned char> byte_array);

        static std::vector<unsigned char> encode(const header &header);
    };
}
