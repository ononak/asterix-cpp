#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr double kI048040RhoMetersPerLsb = 1852.0 / 128.0;
constexpr double kI048040ThetaDegreesPerLsb = 360.0 / 65536.0;
constexpr std::uint8_t kOctetsPerDataItem = 2;

std::uint16_t validateI048040Rho(double rho_m) {
    const auto lsb = std::round(rho_m / kI048040RhoMetersPerLsb);
    if (!std::isfinite(lsb) || lsb < 0.0 || lsb > std::numeric_limits<std::uint16_t>::max()) {
        throw std::out_of_range("Measured rho is outside the I048/040 wire range");
    }
    return static_cast<std::uint16_t>(lsb);
}

std::uint16_t validateI048040Theta(double theta_degrees) {
    if (!std::isfinite(theta_degrees) || theta_degrees < 0.0 || theta_degrees >= 360.0) {
        throw std::out_of_range("Measured theta is outside the I048/040 wire range");
    }
    const auto lsb = std::round(theta_degrees / kI048040ThetaDegreesPerLsb);
    if (lsb > std::numeric_limits<std::uint16_t>::max()) {
        throw std::out_of_range("Measured theta is outside the I048/040 wire range");
    }
    return static_cast<std::uint16_t>(lsb);
}
} // namespace

bool decodeI048_040(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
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
    const auto rho_raw = validateI048040Rho(position.rho_m);
    const auto theta_raw = validateI048040Theta(position.theta_degrees);

    output.push_back(static_cast<std::byte>((rho_raw >> core::kOctetBits) & core::kOctetMask));
    output.push_back(static_cast<std::byte>(rho_raw & core::kOctetMask));
    output.push_back(static_cast<std::byte>((theta_raw >> core::kOctetBits) & core::kOctetMask));
    output.push_back(static_cast<std::byte>(theta_raw & core::kOctetMask));
}

} // namespace asterix::decoder
