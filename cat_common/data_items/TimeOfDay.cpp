#include "cat_common/data_items/TimeOfDay.h"

#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <vector>

namespace asterix::cat_common::data_items {

namespace {
constexpr std::size_t kTimeOfDaySize = 3;
constexpr double kSecondScaleFactor = 128;
} // namespace

TimeOfDay decodeTimeOfDay(core::AsterixStreamReader &reader) {
    const auto bytes = static_cast<double>(reader.readUnsignedBE(kTimeOfDaySize));
    return {.seconds_since_midnight = bytes / kSecondScaleFactor};
}

void encodeTimeOfDay(const TimeOfDay &time, std::vector<std::byte> &data) {
    auto bytes = static_cast<std::size_t>(time.seconds_since_midnight * kSecondScaleFactor);
    for (std::size_t i = 0; i < kTimeOfDaySize; ++i) {
        data.push_back(static_cast<std::byte>(
            (bytes >> (core::kOctetBits * (kTimeOfDaySize - 1 - i))) & core::kOctetMask));
    }
}

} // namespace asterix::cat_common::data_items
