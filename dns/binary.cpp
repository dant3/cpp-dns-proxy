#include "binary.h"

using dns::binary::ByteOrder;

ByteOrder ByteOrder::BigEndian(std::endian::big);
ByteOrder ByteOrder::LittleEndian(std::endian::little);
ByteOrder ByteOrder::Native(std::endian::native);

uint16_t ByteOrder::uint16(const byte_array &byteArray, unsigned int offset) {
    if (_endian == std::endian::little) {
        uint16_t lsb = byteArray[offset];
        uint16_t msb = byteArray[offset + 1];
        return (msb << 8) | lsb;
    } else if (_endian == std::endian::big) {
        uint16_t msb = byteArray[offset];
        uint16_t lsb = byteArray[offset + 1];
        return (msb << 8) | lsb;
    } else {
        throw std::invalid_argument("Mixed endian is not supported");
    }
}

uint32_t ByteOrder::uint32(const byte_array &byteArray, unsigned int offset) {
    if (_endian == std::endian::little) {
        uint16_t lsb = byteArray[offset];
        uint16_t lsb_2 = byteArray[offset + 1];
        uint16_t msb_2 = byteArray[offset + 2];
        uint16_t msb = byteArray[offset + 3];
        return (msb << 24) | (msb_2 << 16) | (lsb_2 << 8) | lsb;
    } else if (_endian == std::endian::big) {
        uint16_t msb = byteArray[offset];
        uint16_t msb_2 = byteArray[offset + 1];
        uint16_t lsb_2 = byteArray[offset + 2];
        uint16_t lsb = byteArray[offset + 3];
        return (msb << 24) | (msb_2 << 16) | (lsb_2 << 8) | lsb;
    } else {
        throw std::invalid_argument("Mixed endian is not supported");
    }
}

void ByteOrder::putUint16(byte_array &byteArray, unsigned int offset, uint16_t value) {
    if (_endian == std::endian::little) {
        // Least significant byte (LSB) goes first
        byteArray[offset] = static_cast<uint8_t>(value & 0xFF);
        // Most significant byte (MSB) goes second
        byteArray[offset + 1] = static_cast<uint8_t>(value >> 8 & 0xFF);
    } else if (_endian == std::endian::big) {
        // Most significant byte (MSB) goes first
        byteArray[offset] = static_cast<uint8_t>(value >> 8 & 0xFF);
        // Least significant byte (LSB) goes second
        byteArray[offset + 1] = static_cast<uint8_t>(value & 0xFF);
    } else {
        throw std::invalid_argument("Mixed endian is not supported");
    }
}

void ByteOrder::putUint32(byte_array &byteArray, unsigned int offset, uint32_t value) {
    if (_endian == std::endian::little) {
        // Least significant byte (LSB) goes first
        byteArray[offset] = static_cast<uint8_t>(value & 0xFF);
        byteArray[offset + 1] = static_cast<uint8_t>(value >> 8 & 0xFF);
        byteArray[offset + 2] = static_cast<uint8_t>(value >> 16 & 0xFF);
        // Most significant byte (MSB) goes last
        byteArray[offset + 3] = static_cast<uint8_t>(value >> 24 & 0xFF);
    } else if (_endian == std::endian::big) {
        // Most significant byte (MSB) goes first
        byteArray[offset] = static_cast<uint8_t>(value >> 24 & 0xFF);
        byteArray[offset + 1] = static_cast<uint8_t>(value >> 16 & 0xFF);
        byteArray[offset + 2] = static_cast<uint8_t>(value >> 8 & 0xFF);
        // Least significant byte (LSB) goes last
        byteArray[offset + 3] = static_cast<uint8_t>(value & 0xFF);
    } else {
        throw std::invalid_argument("Mixed endian is not supported");
    }
}

std::endian ByteOrder::endian() {
    return _endian;
}

ByteOrder::ByteOrder(std::endian endian): _endian(endian) {}
