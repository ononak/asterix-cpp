#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"
#include "utils/Units.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::size_t kFieldSize = 2;
constexpr double kMetersPerSecondPerSpeedLsb = utils::kMetersPerNauticalMile / (1U << 14);
constexpr double kDegreesPerHeadingLsb = utils::kDegreesPerFullTurn / (1U << 16);
} // namespace

bool readI048_200(core::BufferReader &reader, cat048::Cat048TargetReport &record) {

    try {
        record.calculated_track_velocity_in_polar_coordinates.emplace();
        auto speed_raw = reader.readUnsignedBE(kFieldSize);
        auto speed_m_per_s = speed_raw * kMetersPerSecondPerSpeedLsb;
        record.calculated_track_velocity_in_polar_coordinates->groundspeed_m_per_s = speed_m_per_s;

        auto heading_raw = reader.readUnsignedBE(kFieldSize);
        auto heading_degrees = heading_raw * kDegreesPerHeadingLsb;
        record.calculated_track_velocity_in_polar_coordinates->heading_degrees = heading_degrees;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI048_200(const cat048::CalculatedTrackVelocityInPolarCoordinates &track_velocity,
                   std::vector<std::byte> &output) {
    auto speed_raw =
        static_cast<std::size_t>(track_velocity.groundspeed_m_per_s / kMetersPerSecondPerSpeedLsb);
    const auto speed_bytes = core::asBytes(static_cast<std::uint16_t>(speed_raw));
    std::ranges::copy(speed_bytes, std::back_inserter(output));

    auto heading_raw =
        static_cast<std::size_t>(track_velocity.heading_degrees / kDegreesPerHeadingLsb);
    const auto heading_bytes = core::asBytes(static_cast<std::uint16_t>(heading_raw));
    std::ranges::copy(heading_bytes, std::back_inserter(output));
}

} // namespace asterix::data_items
