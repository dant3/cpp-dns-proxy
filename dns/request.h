#pragma once

#include "header.h"
#include "question.h"

namespace dns {
    /*
        DNS query
        Shown below is the hexdump (gathered via tcpdump and xxd) for an A-record query for www.northeastern.edu.

        0000000: db42 0100 0001 0000 0000 0000 0377 7777 .B...........www
        0000010: 0c6e 6f72 7468 6561 7374 6572 6e03 6564 .northeastern.ed
        0000020: 7500 0001 0001 u.....
    */
    struct request {
        header header;
        question question;

        static request decode(std::vector<unsigned char> packet) {
            return request {
                header::decode(std::vector(packet.begin(), packet.begin() + 12)),
                question::decode(std::vector(packet.begin() + 12, packet.end()))
            };
        }
    };
}