#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"
#include "utils/Units.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::size_t kFieldSize = 1;
constexpr double kMetersPerPositionLsb = utils::kMetersPerNauticalMile / 128.0;
constexpr double kMetersPerSecondPerSpeedLsb = utils::kMetersPerNauticalMile / (1U << 14);
constexpr double kDegreesPerHeadingLsb = utils::kDegreesPerFullTurn / (1U << 12);
} // namespace

bool readI048_210(core::BufferReader &reader, cat048::Cat048TargetReport &record) {
    try {
        auto x_raw = reader.readUnsignedBE(kFieldSize);
        auto y_raw = reader.readUnsignedBE(kFieldSize);
        auto sigma_x_m = x_raw * kMetersPerPositionLsb;
        auto sigma_y_m = y_raw * kMetersPerPositionLsb;
        record.track_quality.emplace();
        record.track_quality->sigma_x_m = sigma_x_m;
        record.track_quality->sigma_y_m = sigma_y_m;

        auto speed_raw = reader.readUnsignedBE(kFieldSize);
        auto heading_raw = reader.readUnsignedBE(kFieldSize);
        auto sigma_groundspeed_m_per_s = speed_raw * kMetersPerSecondPerSpeedLsb;
        auto sigma_heading_degrees = heading_raw * kDegreesPerHeadingLsb;
        record.track_quality->sigma_groundspeed_m_per_s = sigma_groundspeed_m_per_s;
        record.track_quality->sigma_heading_degrees = sigma_heading_degrees;

    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI048_210(const cat048::TrackQuality &track_quality, std::vector<std::byte> &output) {
    output.push_back(static_cast<std::byte>(track_quality.sigma_x_m / kMetersPerPositionLsb));
    output.push_back(static_cast<std::byte>(track_quality.sigma_y_m / kMetersPerPositionLsb));
    output.push_back(static_cast<std::byte>(track_quality.sigma_groundspeed_m_per_s /
                                            kMetersPerSecondPerSpeedLsb));
    output.push_back(
        static_cast<std::byte>(track_quality.sigma_heading_degrees / kDegreesPerHeadingLsb));
}

} // namespace asterix::data_items
