#ifndef UTILS_ICAO_CHARACTERS_H
#define UTILS_ICAO_CHARACTERS_H

#include <cstdint>
#include <stdexcept>

namespace asterix::utils {

inline char decodeIcaoCharacter(std::uint8_t code) {
    if (code >= 1 && code <= 26) {
        return static_cast<char>('A' + code - 1);
    }
    if (code >= 48 && code <= 57) {
        return static_cast<char>('0' + code - 48);
    }
    if (code == 32) {
        return ' ';
    }
    throw std::invalid_argument("Unsupported ICAO character code");
}

inline std::uint8_t encodeIcaoCharacter(char character) {
    if (character >= 'A' && character <= 'Z') {
        return static_cast<std::uint8_t>(character - 'A' + 1);
    }
    if (character >= '0' && character <= '9') {
        return static_cast<std::uint8_t>(character - '0' + 48);
    }
    if (character == ' ') {
        return 32;
    }
    throw std::invalid_argument("Unsupported ICAO character");
}

} // namespace asterix::utils

#endif // UTILS_ICAO_CHARACTERS_H
