#include "core/AsterixStreamReader.h"

#include <bit>
#include <climits>
#include <stdexcept>

namespace asterix::core {
namespace {

static_assert(CHAR_BIT == 8, "ASTERIX requires 8-bit bytes");

void validateByteCount(std::size_t byte_count) {
    if (byte_count == 0 || byte_count > sizeof(std::uint32_t)) {
        throw std::invalid_argument("Integer byte count must be between 1 and 4");
    }
}

} // namespace

AsterixStreamReader::AsterixStreamReader(std::span<const std::byte> bytes) noexcept
    : bytes_(bytes) {}

std::size_t AsterixStreamReader::offset() const noexcept { return offset_; }

std::size_t AsterixStreamReader::remaining() const noexcept { return bytes_.size() - offset_; }

std::span<const std::byte> AsterixStreamReader::readBytes(std::size_t count) {
    if (remaining() < count) {
        throw std::out_of_range("Attempt to read beyond the end of the stream");
    }

    const auto result = bytes_.subspan(offset_, count);
    offset_ += count;
    return result;
}

std::uint32_t AsterixStreamReader::readUnsignedBE(std::size_t byte_count) {
    validateByteCount(byte_count);
    if (remaining() < byte_count) {
        throw std::out_of_range("Attempt to read beyond the end of the stream");
    }

    std::uint32_t result = 0;
    for (std::size_t i = 0; i < byte_count; ++i) {
        result = (result << CHAR_BIT) | std::to_integer<std::uint32_t>(bytes_[offset_ + i]);
    }
    offset_ += byte_count;
    return result;
}

std::int32_t AsterixStreamReader::readSignedBE(std::size_t byte_count) {
    auto result = readUnsignedBE(byte_count);
    const auto bit_count = byte_count * CHAR_BIT;

    if (bit_count < 32) {
        const auto sign_bit_mask = std::uint32_t{1} << (bit_count - 1);
        if (result & sign_bit_mask) {
            result |= ~((std::uint32_t{1} << bit_count) - 1);
        }
    }

    return std::bit_cast<std::int32_t>(result);
}

} // namespace asterix::core
