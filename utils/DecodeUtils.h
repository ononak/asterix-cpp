#ifndef DECODE_UTILS_H
#define DECODE_UTILS_H

#include <bit>
#include <cstddef>
#include <cstdint>

namespace asterix {
namespace utils {

inline std::uint8_t unpackField(const std::uint8_t data, std::size_t mask) {
    return (data & mask) >> std::countr_zero(mask);
}
} // namespace utils
} // namespace asterix

#endif // DECODE_UTILS_H