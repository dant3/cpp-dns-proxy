#ifndef MICROSERVICE_BINARY_H
#define MICROSERVICE_BINARY_H
#include <bit>
#include <vector>

typedef std::vector<unsigned char> byte_array;

namespace dns {
    namespace binary {
        class ByteOrder {
        public:
            uint16_t uint16(const byte_array &byteArray, unsigned int offset);
            uint32_t uint32(const byte_array &byteArray, unsigned int offset);

            void putUint16(byte_array &byteArray, unsigned int offset, uint16_t value);
            void putUint32(byte_array &byteArray, unsigned int offset, uint32_t value);

            std::endian endian();

            static ByteOrder BigEndian;
            static ByteOrder LittleEndian;
            static ByteOrder Native;

        private:
            ByteOrder(std::endian endian);
            std::endian _endian;
        };
    }
};


#endif //MICROSERVICE_BINARY_H
