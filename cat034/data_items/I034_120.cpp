#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"
#include "utils/Units.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::uint8_t kHeightDataSize = 2;
constexpr std::uint8_t kPositionDataSize = 3;
constexpr double kDegreeScale = utils::kDegreesPerFullTurn / (1 << 24);

} // namespace

bool readI034_120(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {

    try {
        record.data_source_position = cat034::DataSourcePosition{};
        record.data_source_position->height_m =
            static_cast<double>(reader.readSignedBE(kHeightDataSize));
        const auto latitude_raw = reader.readSignedBE(kPositionDataSize);
        record.data_source_position->latitude_degrees =
            static_cast<double>(latitude_raw * kDegreeScale);
        const auto longitude_raw = reader.readSignedBE(kPositionDataSize);
        record.data_source_position->longitude_degrees =
            static_cast<double>(longitude_raw * kDegreeScale);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI034_120(const cat034::DataSourcePosition &data_source_position,
                   std::vector<std::byte> &output) {

    const auto height_raw = std::round(data_source_position.height_m);
    auto height_bytes = core::asBytes<std::uint16_t>(static_cast<std::int16_t>(height_raw));
    std::ranges::copy(height_bytes, std::back_inserter(output));

    const auto latitude_raw =
        static_cast<std::int32_t>(std::round(data_source_position.latitude_degrees / kDegreeScale));
    auto latitude_bytes = core::asBytes<std::uint32_t>(static_cast<std::uint32_t>(latitude_raw));
    std::ranges::copy(latitude_bytes | std::views::drop(1), std::back_inserter(output));

    const auto longitude_raw = static_cast<std::int32_t>(
        std::round(data_source_position.longitude_degrees / kDegreeScale));
    auto longitude_bytes = core::asBytes<std::uint32_t>(static_cast<std::uint32_t>(longitude_raw));
    std::ranges::copy(longitude_bytes | std::views::drop(1), std::back_inserter(output));
}

} // namespace asterix::data_items
