#include "cat_common/data_items/DataSourceIdentifier.h"

#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace asterix::cat_common::data_items {
namespace {

constexpr std::size_t kDsiComponentByteSize = 1;

} // namespace

core::Dsi decodeDsi(core::AsterixStreamReader &reader) {
    const auto sac = reader.readUnsignedBE(kDsiComponentByteSize);
    const auto sic = reader.readUnsignedBE(kDsiComponentByteSize);
    return {static_cast<std::uint8_t>(sac), static_cast<std::uint8_t>(sic)};
}

void encodeDsi(const core::Dsi &dsi, std::vector<std::byte> &output) {
    output.insert(output.end(), {static_cast<std::byte>(dsi.sac), static_cast<std::byte>(dsi.sic)});
}

} // namespace asterix::cat_common::data_items
