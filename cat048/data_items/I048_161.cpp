#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::uint16_t kTrackNumberMask = 0x0FFF;
constexpr std::uint8_t kTrackNumberDataSize = 2;

} // namespace

bool decodeI048_161(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        auto track_number = reader.readUnsignedBE(kTrackNumberDataSize);
        record.track_number.emplace();
        record.track_number->number = static_cast<std::uint16_t>(track_number & kTrackNumberMask);
    } catch (const std::out_of_range &error) {
        std::cerr << "Error decoding I048/161: " << error.what() << std::endl;
        return false;
    }

    return true;
}

void encodeI048_161(const cat048::TrackNumber &track_number, std::vector<std::byte> &data) {
    const auto raw_track_number =
        static_cast<std::uint16_t>(track_number.number & kTrackNumberMask);
    const auto bytes = core::asBytes(raw_track_number);
    std::ranges::copy(bytes, std::back_inserter(data));
}

} // namespace asterix::decoder
