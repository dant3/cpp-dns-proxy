#include "string_utils.h"
#include <vector>

std::string stripWhitespace(const std::string& str) {
    std::string result = str;
    result.erase(remove_if(result.begin(), result.end(), isspace), result.end());
    return std::move(result);
}

std::vector<unsigned char> binaryString(const std::string& str) {
    std::string binaryString = stripWhitespace(str);

    if (binaryString.length() % 2 != 0) {
        throw std::invalid_argument("Hex string must have an even length.");
    }

    std::vector<unsigned char> byteArray;
    byteArray.reserve(binaryString.length() / 2); // Pre-allocate memory for efficiency

    for (size_t i = 0; i < binaryString.length(); i += 2) {
        std::string byteString = binaryString.substr(i, 2);
        try {
            // Convert the two-character hex string to an integer, base 16
            // and cast it to unsigned char
            unsigned char byteValue = static_cast<unsigned char>(std::stoi(byteString, nullptr, 16));
            byteArray.push_back(byteValue);
        } catch (const std::invalid_argument& e) {
            throw std::invalid_argument("Invalid hexadecimal character in string: " + byteString);
        } catch (const std::out_of_range& e) {
            throw std::out_of_range("Hexadecimal value out of byte range: " + byteString);
        }
    }
    return byteArray;
}