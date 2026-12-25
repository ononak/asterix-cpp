#ifndef CORE_ASTERIXPROTOCOL_H
#define CORE_ASTERIXPROTOCOL_H

#include <cstddef>
#include <cstdint>

namespace asterix::core {

inline constexpr std::uint8_t kFxMask = 0x01;
inline constexpr std::uint8_t kOctetBits = 8;
inline constexpr std::uint8_t kOctetMask = 0xFF;

enum class AsterixMessageCategory : std::size_t {
    Cat034 = 34,
    Cat048 = 48,
    Cat062 = 62,
};

} // namespace asterix::core

#endif // CORE_ASTERIXPROTOCOL_H
