#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::size_t kFieldSize = 2;
constexpr double kMetersPerSecondPerSpeedLsb = 1852.0 / (1U << 14);
constexpr double kDegreesPerHeadingLsb = 360.0 / (1U << 16);
} // namespace

bool decodeI048_200(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {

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

void encodeI048_200(const cat048::CalculatedTrackVelocityInPolarCoordinates &track_velocity,
                    std::vector<std::byte> &output) {
    auto speed_raw =
        static_cast<std::size_t>(track_velocity.groundspeed_m_per_s / kMetersPerSecondPerSpeedLsb);
    output.push_back(static_cast<std::byte>((speed_raw >> core::kOctetBits) & core::kOctetMask));
    output.push_back(static_cast<std::byte>(speed_raw & core::kOctetMask));

    auto heading_raw =
        static_cast<std::size_t>(track_velocity.heading_degrees / kDegreesPerHeadingLsb);
    output.push_back(static_cast<std::byte>((heading_raw >> core::kOctetBits) & core::kOctetMask));
    output.push_back(static_cast<std::byte>(heading_raw & core::kOctetMask));
}

} // namespace asterix::decoder
