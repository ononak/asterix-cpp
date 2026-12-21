#include "decoder/CommonDataItemDecoders.h"

#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <cstdint>

namespace asterix {
namespace decoder {
namespace {

constexpr std::size_t kDataSourceIdentifierByteSize = 0x01;

} // namespace

model::DataSourceIdentifier decodeDataSourceIdentifier(core::AsterixStreamReader &reader) {
    const auto sac = reader.readUnsignedBE(kDataSourceIdentifierByteSize);
    const auto sic = reader.readUnsignedBE(kDataSourceIdentifierByteSize);
    return {static_cast<std::uint8_t>(sac), static_cast<std::uint8_t>(sic)};
}

} // namespace decoder
} // namespace asterix
