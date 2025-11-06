#include "response.h"

dns::decoded<dns::response> dns::response::decode(const byte_array &data) {
    dns::decoded<dns::response> result;
    result.data.header = dns::header::decode(data);
    auto question = dns::question::decode(byte_array(data.begin() + 12, data.end()));
    result.data.question = question.data;
    auto answer = answer::decode(byte_array(data.begin() + 12 + question.offset, data.end()));
    result.data.answer = answer.data;
    result.offset = 12 + question.offset + answer.offset;

    return result;
}

byte_array dns::response::encode(const response &response) {
    byte_array header = dns::header::encode(response.header);
    byte_array question = dns::question::encode(response.question);
    byte_array answer = dns::answer::encode(response.answer);

    header.reserve(header.size() + question.size() + answer.size());
    std::copy(question.begin(), question.end(), std::back_inserter(header));
    std::copy(answer.begin(), answer.end(), std::back_inserter(header));

    return header;
}
