#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::size_t kAntennaRotationPeriodDataSize = 2;
constexpr double kAntennaRotationScalePerBit = 1.0 / 128.0;

} // namespace

bool readI034_041(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {
    try {
        const auto raw_period = reader.readUnsignedBE(kAntennaRotationPeriodDataSize);
        const auto period = static_cast<double>(raw_period) * kAntennaRotationScalePerBit;
        record.antenna_rotation_period = period;
    } catch (const std::out_of_range &e) {
        std::cerr << e.what() << '\n';
        return false;
    }

    return true;
}

void writeI034_041(const cat034::AntennaRotationPeriod &antenna_rotation_period,
                   std::vector<std::byte> &output) {
    const auto raw_period =
        static_cast<std::uint16_t>(antenna_rotation_period / kAntennaRotationScalePerBit);
    const auto bytes = core::asBytes(raw_period);
    std::ranges::copy(bytes, std::back_inserter(output));
}

} // namespace asterix::data_items
