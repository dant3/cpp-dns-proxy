#pragma once

#include "answer.h"
#include "header.h"
#include "question.h"

namespace dns {
    struct packet {
        header header;
        std::vector<question> questions;
        std::vector<answer> answers;
    };
}
