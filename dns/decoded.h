#pragma once

namespace dns {
    template <typename T>
    struct decoded {
        T data;
        unsigned int offset;
    };
} // dns
