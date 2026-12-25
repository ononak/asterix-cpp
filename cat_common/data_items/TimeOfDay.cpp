#include "cat_common/data_items/TimeOfDay.h"

#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <vector>

namespace asterix::cat_common::data_items {

namespace {
constexpr std::size_t TimeOfDaySize = 3;
constexpr double kSecondScaleFactor = 128;
} // namespace

TimeOfDay decodeTimeOfDay(core::AsterixStreamReader &reader) {
    TimeOfDay time_of_day{-1};

    const auto bytes = static_cast<double>(reader.readUnsignedBE(TimeOfDaySize));
    time_of_day.seconds_since_midnight = bytes / static_cast<std::size_t>(kSecondScaleFactor);
    return time_of_day;
}

void encodeTimeOfDay(const TimeOfDay &time, std::vector<std::byte> &data) {
    auto bytes = static_cast<std::size_t>(time.seconds_since_midnight * kSecondScaleFactor);
    for (std::size_t i = 0; i < TimeOfDaySize; ++i) {
        data.push_back(
            static_cast<std::byte>((bytes >> (core::kOctetBits * (TimeOfDaySize - 1 - i))) & 0xFF));
    }
}

} // namespace asterix::cat_common::data_items
