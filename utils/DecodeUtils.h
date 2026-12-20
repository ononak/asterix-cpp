#ifndef DECODE_UTILS_H
#define DECODE_UTILS_H

#include <bit>
#include <cstdint>

namespace asterix {
namespace utils {

inline uint8_t unpackField(const uint8_t data, size_t mask) {
    return (data & mask) >> std::countr_zero(mask);
}


} // namespace utils
} // namespace asterix



#endif // DECODE_UTILS_H