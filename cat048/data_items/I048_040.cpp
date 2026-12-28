#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"
#include "core/Units.h"
#include "core/Utils.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr double kI048040RhoMetersPerLsb = core::kMetersPerNauticalMile / 256.0;
constexpr double kI048040ThetaDegreesPerLsb = core::kDegreesPerFullTurn / 65536.0;
constexpr std::uint8_t kOctetsPerDataItem = 2;
} // namespace

bool decodeI048_040(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        const auto rho_raw = reader.readUnsignedBE(kOctetsPerDataItem);
        const auto theta_raw = reader.readUnsignedBE(kOctetsPerDataItem);

        cat048::MeasuredPositionInPolarCoordinates position;
        position.rho_m = static_cast<double>(rho_raw) * kI048040RhoMetersPerLsb;
        position.theta_degrees = static_cast<double>(theta_raw) * kI048040ThetaDegreesPerLsb;
        record.measured_position_in_polar_coordinates = position;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void encodeI048_040(const cat048::MeasuredPositionInPolarCoordinates &position,
                    std::vector<std::byte> &output) {
    const auto rho_raw =
        static_cast<std::uint32_t>(std::round(position.rho_m / kI048040RhoMetersPerLsb));
    const auto theta_raw =
        static_cast<std::uint32_t>(std::round(position.theta_degrees / kI048040ThetaDegreesPerLsb));

    const auto rho_bytes = core::asBytes(static_cast<std::uint16_t>(rho_raw));
    const auto theta_bytes = core::asBytes(static_cast<std::uint16_t>(theta_raw));
    std::ranges::copy(rho_bytes, std::back_inserter(output));
    std::ranges::copy(theta_bytes, std::back_inserter(output));
}

} // namespace asterix::decoder
