#ifndef CORE_ASTERIX_STREAM_READER_H
#define CORE_ASTERIX_STREAM_READER_H

#include <cstddef>
#include <cstdint>
#include <span>

namespace asterix::core {

class AsterixStreamReader {
  public:
    explicit AsterixStreamReader(std::span<const std::byte> bytes) noexcept;

    [[nodiscard]] std::size_t offset() const noexcept;
    [[nodiscard]] std::size_t remaining() const noexcept;
    [[nodiscard]] std::span<const std::byte> readBytes(std::size_t count);
    [[nodiscard]] std::uint32_t readUnsignedBE(std::size_t byte_count);
    [[nodiscard]] std::int32_t readSignedBE(std::size_t byte_count);

  private:
    std::span<const std::byte> bytes_;
    std::size_t offset_ = 0;
};

} // namespace asterix::core

#endif // CORE_ASTERIX_STREAM_READER_H
