#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"
#include "core/WireFormat.h"
#include "utils/Units.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::size_t kErrorDataSize = 2;
constexpr double kRangeMeterPerLsb = utils::kMetersPerNauticalMile / 128.0;
constexpr double kAzimuthDegreesPerLsb = utils::kDegreesPerFullTurn / 16384.0;

std::int16_t decodeSignedOctet(std::uint16_t raw_value) {
    const auto value = static_cast<std::uint16_t>(raw_value & 0xFF);
    return (value & 0x80) != 0 ? static_cast<std::int16_t>(value - 0x100)
                               : static_cast<std::int16_t>(value);
}
} // namespace

bool readI034_090(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {
    try {
        const auto raw_error = static_cast<std::uint16_t>(reader.readUnsignedBE(kErrorDataSize));
        const auto range_raw = decodeSignedOctet(raw_error >> core::kOctetBits);
        const auto azimuth_raw = decodeSignedOctet(raw_error);

        record.collimation_error = cat034::CollimationError{
            .range_error_m = static_cast<double>(range_raw) * kRangeMeterPerLsb,
            .azimuth_error_degrees = static_cast<double>(azimuth_raw) * kAzimuthDegreesPerLsb,
        };
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI034_090(const cat034::CollimationError &collimation_error,
                   std::vector<std::byte> &output) {
    const auto range_raw =
        static_cast<std::int16_t>(std::round(collimation_error.range_error_m / kRangeMeterPerLsb));
    const auto azimuth_raw = static_cast<std::int16_t>(
        std::round(collimation_error.azimuth_error_degrees / kAzimuthDegreesPerLsb));

    output.push_back(static_cast<std::byte>(static_cast<std::uint8_t>(range_raw)));
    output.push_back(static_cast<std::byte>(static_cast<std::uint8_t>(azimuth_raw)));
}

} // namespace asterix::data_items
