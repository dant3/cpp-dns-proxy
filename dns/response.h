#pragma once

#include "answer.h"
#include "header.h"
#include "question.h"

namespace dns {
    /*
        DNS response
        Shown below is the hexdump (gathered via tcpdump and xxd) for the query above.

        0000000: db42 8180 0001 0001 0000 0000 0377 7777 .B...........www
        0000010: 0c6e 6f72 7468 6561 7374 6572 6e03 6564 .northeastern.ed
        0000020: 7500 0001 0001 c00c 0001 0001 0000 0258 u..............X
        0000030: 0004 9b21 1144 ...!.D
    */
    struct response {
        header header;
        question question;
        answer answer;

        static decoded<response> decode(const byte_array& data);
        static byte_array encode(const response& response);
    };
}
