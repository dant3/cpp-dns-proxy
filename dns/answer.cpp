#include "answer.h"

#include "decoded.h"
#include "qname.h"

dns::decoded<dns::answer> dns::answer::decode(const byte_array &data) {
    decoded<std::string> name = dns::qname::decode(data);
    binary::ByteOrder byte_order = dns::binary::ByteOrder::BigEndian;
    uint16_t rdlength = byte_order.uint16(data, name.offset + 8);
    byte_array rdata;
    rdata.reserve(rdlength);
    int rdata_offset = name.offset + 10;
    auto rdata_begin = data.begin() + rdata_offset;
    auto rdata_end = rdata_begin + rdlength;
    std::copy(rdata_begin, rdata_end, std::back_inserter(rdata));

    dns::decoded<dns::answer> result;
    result.data.name = name.data;
    result.data.atype = byte_order.uint16(data, name.offset);
    result.data.aclass = byte_order.uint16(data, name.offset + 2);
    result.data.ttl = byte_order.uint32(data, name.offset + 4);
    result.data.rdata = rdata;
    result.offset = rdata_offset + rdlength;
    return std::move(result);
}

byte_array dns::answer::encode(const answer &answer) {
    byte_array name = dns::qname::encode(answer.name);
    byte_array result(10);
    binary::ByteOrder byte_order = dns::binary::ByteOrder::BigEndian;
    byte_order.putUint16(result, 0, answer.atype);
    byte_order.putUint16(result, 2, answer.aclass);
    byte_order.putUint32(result, 4, answer.ttl);
    byte_order.putUint16(result, 8, answer.rdata.size());

    std::copy(answer.rdata.begin(), answer.rdata.end(), result.begin() + 10);

    return result;
}
