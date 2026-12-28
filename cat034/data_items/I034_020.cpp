#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034Record.h"
#include "cat034/Types.h"
#include "core/AsterixStreamReader.h"
#include "core/Units.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::size_t kSectorNumberSize = 1;
constexpr double kAzimuthDegreesScale = core::kDegreesPerFullTurn / 256.0;
} // unnamed namespace

bool decodeI034_020(core::AsterixStreamReader &reader, cat034::Cat034Record &record) {
    try {
        auto azimuth_degrees =
            static_cast<double>(reader.readUnsignedBE(kSectorNumberSize)) * kAzimuthDegreesScale;

        record.sector_number.emplace();
        record.sector_number->azimuth_degrees = azimuth_degrees;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void encodeI034_020(const cat034::SectorNumber &sector_number, std::vector<std::byte> &output) {
    auto azimuth_value =
        static_cast<std::uint8_t>(sector_number.azimuth_degrees / kAzimuthDegreesScale);
    output.push_back(static_cast<std::byte>(azimuth_value));
}

} // namespace asterix::decoder
