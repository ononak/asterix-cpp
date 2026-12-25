#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr double kI048042MeterPerLsb = 1852.0 / 128;
constexpr std::uint8_t kOctetsPerDataItem = 2;

std::int16_t validateI048042Coordinate(double coordinate_m) {
    const auto lsb = std::round(coordinate_m / kI048042MeterPerLsb);
    if (!std::isfinite(lsb) || lsb < std::numeric_limits<std::int16_t>::min() ||
        lsb > std::numeric_limits<std::int16_t>::max()) {
        throw std::out_of_range("Cartesian position coordinate out of range");
    }
    return static_cast<std::int16_t>(lsb);
}
} // namespace

bool decodeI048_042(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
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

void encodeI048_042(const cat048::CalculatedPositionInCartesianCoordinates &position,
                    std::vector<std::byte> &data) {
    const auto x_raw = validateI048042Coordinate(position.x_m);
    const auto y_raw = validateI048042Coordinate(position.y_m);

    const auto x_unsigned = static_cast<std::uint16_t>(x_raw);
    const auto y_unsigned = static_cast<std::uint16_t>(y_raw);

    data.push_back(static_cast<std::byte>((x_unsigned >> core::kOctetBits) & core::kOctetMask));
    data.push_back(static_cast<std::byte>(x_unsigned & core::kOctetMask));
    data.push_back(static_cast<std::byte>((y_unsigned >> core::kOctetBits) & core::kOctetMask));
    data.push_back(static_cast<std::byte>(y_unsigned & core::kOctetMask));
}

} // namespace asterix::decoder
