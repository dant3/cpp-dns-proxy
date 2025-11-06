#include "question.h"

namespace {
    dns::binary::ByteOrder byteOrder = dns::binary::ByteOrder::BigEndian;
}

dns::decoded<dns::question> dns::question::decode(const byte_array &byte_array) {
    dns::decoded<dns::question> result;
    question& question = result.data;

    decoded<std::string> qname = qname::decode(byte_array);
    question.qname = qname.data;

    question.qtype = byteOrder.uint16(byte_array, qname.offset);
    question.qclass = byteOrder.uint16(byte_array, qname.offset + 2);
    result.offset = qname.offset + 4;
    return result;
}

byte_array dns::question::encode(const question &question) {
    byte_array result = qname::encode(question.qname);
    size_t qtypeOffset = result.size();
    result.resize(result.size() + 4);

    byteOrder.putUint16(result, qtypeOffset, question.qtype);
    byteOrder.putUint16(result, qtypeOffset + 2, question.qclass);

    return std::move(result);
}
