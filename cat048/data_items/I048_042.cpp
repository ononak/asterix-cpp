#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"
#include "utils/Units.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr double kI048042MeterPerLsb = utils::kMetersPerNauticalMile / 128;
constexpr std::uint8_t kOctetsPerDataItem = 2;
} // namespace

bool readI048_042(core::BufferReader &reader, cat048::Cat048TargetReport &record) {
    try {
        auto x_raw = reader.readSignedBE(kOctetsPerDataItem);
        auto y_raw = reader.readSignedBE(kOctetsPerDataItem);

        record.calculated_position_in_cartesian_coordinates =
            cat048::CalculatedPositionInCartesianCoordinates{.x_m = x_raw * kI048042MeterPerLsb,
                                                             .y_m = y_raw * kI048042MeterPerLsb};
    } catch (const std::out_of_range &error) {
        std::cerr << "Out of range error: " << error.what() << std::endl;
        return false;
    }

    return true;
}

void writeI048_042(const cat048::CalculatedPositionInCartesianCoordinates &position,
                   std::vector<std::byte> &data) {
    const auto x_raw = static_cast<std::int32_t>(std::round(position.x_m / kI048042MeterPerLsb));
    const auto y_raw = static_cast<std::int32_t>(std::round(position.y_m / kI048042MeterPerLsb));

    const auto x_unsigned = static_cast<std::uint16_t>(x_raw);
    const auto y_unsigned = static_cast<std::uint16_t>(y_raw);

    const auto x_bytes = core::asBytes(x_unsigned);
    const auto y_bytes = core::asBytes(y_unsigned);
    std::ranges::copy(x_bytes, std::back_inserter(data));
    std::ranges::copy(y_bytes, std::back_inserter(data));
}

} // namespace asterix::data_items
