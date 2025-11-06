#include "qname.h"
#include <sstream>
#include <vector>

namespace {
    std::vector<std::string> splitString(const std::string &s, char delimiter) {
        std::vector<std::string> tokens;
        std::string token;
        std::stringstream ss(s); // Initialize stringstream with the input string

        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }
}

dns::qname_length dns::qname_length::decode(std::vector<unsigned char> data) {
    unsigned char firstByte = data[0];
    if (hasBit(firstByte, 0) && hasBit(firstByte, 1)) {
        // it's a pointer...
        std::vector<unsigned char> pointerData =
                std::vector<unsigned char>(data.begin(), data.begin() + 2);

        setBitTo(pointerData, 0, false);
        setBitTo(pointerData, 1, false);

        uint16_t pointer;
        std::memcpy(&pointer, &pointerData[0], sizeof(uint16_t));
        return qname_length{0, pointer};
    } else {
        // it's a length
        return qname_length{firstByte, 0};
    }
}

byte_array dns::qname_length::encode(const qname_length& length) {
    if (length.length > 0) {
        byte_array result(1);
        unsigned char firstByte = length.length;
        firstByte = setBitTo(firstByte, 0, false);
        firstByte = setBitTo(firstByte, 1, false);

        result[0] = firstByte;

        return std::move(result);
    } else if (length.pointer > 0) {
        byte_array result(2);
        binary::ByteOrder byteOrder = binary::ByteOrder::BigEndian;
        byteOrder.putUint16(result, 0, length.pointer);
        setBitTo(result, 0, true);
        setBitTo(result, 1, true);
        return std::move(result);
    } else {
        throw std::invalid_argument("Invalid qname_length argument");
    }
}

byte_array dns::qname_length::encode(uint8_t length) {
    return std::move(encode(qname_length{ length, 0 }));
}

dns::decoded<std::string> dns::qname::decode(std::vector<unsigned char> data) {
    unsigned int i = 0;
    std::ostringstream string_builder;
    while (true) {
        qname_length qname_length = qname_length::decode(
            std::vector(data.begin() + i, data.begin() + i + 2)
        );
        if (qname_length.pointer != 0) {
            // TODO: add support for pointers
            throw std::invalid_argument("qname pointers are not supported yet");
        }
        if (qname_length.length == 0) {
            return std::move(decoded{
                string_builder.str(),
                i + 1
            });
        }

        uint8_t lastCharIndex = i + qname_length.length;
        if (i != 0) {
            string_builder.put('.');
        }
        std::copy(
            data.begin() + i + 1,
            data.begin() + lastCharIndex + 1,
            std::ostream_iterator<unsigned char>(string_builder)
        );

        i = lastCharIndex + 1;
    }
}

byte_array dns::qname::encode(const std::string &name) {
    std::vector<std::string> parts = splitString(name, '.');
    int size = name.length() + 2; // 1 is for preceding the size, 1 is for \0
    byte_array result;
    result.reserve(size);

    unsigned int i = 0;
    for (const std::string& part : parts) { // Iterates over a const reference (prevents accidental modification)
        byte_array length = qname_length::encode(part.length());
        std::copy(length.begin(), length.end(), std::inserter(result, result.begin() + i));

        std::copy(
            part.begin(),
            part.end(),
            std::inserter(result, result.begin() + i + length.size())
        );

        i = i + length.size() + part.size();
    }
    result.push_back('\0');

    return std::move(result);
}
