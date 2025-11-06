#include "header.h"

namespace {
    dns::binary::ByteOrder byteOrder = dns::binary::ByteOrder::BigEndian;
}

dns::header dns::header::decode(std::vector<unsigned char> byte_array)  {
    header header;

    header.id = byteOrder.uint16(byte_array, 0);
    header.qr = hasBit(byte_array.at(2), 0);
    header.opcode = setBitTo(byte_array.at(2), 0, false) >> 3;
    header.aa = hasBit(byte_array.at(2), 5);
    header.tc = hasBit(byte_array.at(2), 6);
    header.rd = hasBit(byte_array.at(2), 7);
    header.ra = hasBit(byte_array.at(3), 0);
    header.rcode = setBitTo(byte_array.at(3), 0, false);
    header.qdcount = byteOrder.uint16(byte_array, 4);
    header.ancount = byteOrder.uint16(byte_array, 6);
    header.nscount = byteOrder.uint16(byte_array, 8);
    header.arcount = byteOrder.uint16(byte_array, 10);

    return std::move(header);
}

std::vector<unsigned char> dns::header::encode(const header &header)  {
    std::vector<unsigned char> result(12);

    byteOrder.putUint16(result, 0, header.id);
    unsigned char firstFlagByte = header.opcode << 3;
    firstFlagByte = setBitTo(firstFlagByte, 0, header.qr);
    firstFlagByte = setBitTo(firstFlagByte, 5, header.aa);
    firstFlagByte = setBitTo(firstFlagByte, 6, header.tc);
    firstFlagByte = setBitTo(firstFlagByte, 7, header.rd);
    result[2] = firstFlagByte;

    unsigned char secondFlagByte = header.rcode;
    secondFlagByte = setBitTo(secondFlagByte, 0, header.ra);
    result[3] = secondFlagByte;

    byteOrder.putUint16(result, 4, header.qdcount);
    byteOrder.putUint16(result, 6, header.ancount);
    byteOrder.putUint16(result, 8, header.nscount);
    byteOrder.putUint16(result, 10, header.arcount);
    return std::move(result);
}