#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::uint16_t kTrackNumberMask = 0x0FFF;
constexpr std::uint8_t kTrackNumberDataSize = 2;

} // namespace

bool decodeI048_161(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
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
    auto raw_track_number = static_cast<std::uint16_t>(track_number.number) & kTrackNumberMask;
    data.push_back(
        static_cast<std::byte>((raw_track_number >> core::kOctetBits) & core::kOctetMask));
    data.push_back(static_cast<std::byte>(raw_track_number & core::kOctetMask));
}

} // namespace asterix::decoder
