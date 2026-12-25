#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::uint8_t kDataSize = 2;
constexpr std::uint16_t kVMask = 0x8000;
constexpr std::uint16_t kGMask = 0x4000;
constexpr std::uint16_t kFlightLevelSignMask = 0x2000;
constexpr std::uint16_t kFlightLevelMask = 0x3FFF;
constexpr double kFeetPerFlightLevelLsb = 25.0;

constexpr DataItemSetter<cat048::FlightLevel, std::uint16_t> kFlightLevelSetter[]{
    {.mask = kVMask,
     .setter = [](cat048::FlightLevel &record, std::uint16_t value) { record.v = value; }},
    {.mask = kGMask,
     .setter = [](cat048::FlightLevel &record, std::uint16_t value) { record.g = value; }},
    {.mask = kFlightLevelMask, .setter = [](cat048::FlightLevel &record, std::uint16_t value) {
         auto raw = static_cast<std::int32_t>(value);
         if ((value & kFlightLevelSignMask) != 0) {
             raw -= static_cast<std::int32_t>(kFlightLevelMask) + 1;
         }
         record.flight_level_ft = raw * kFeetPerFlightLevelLsb;
     }}};

constexpr DataItemGetter<cat048::FlightLevel, std::uint16_t> kFlightLevelGetter[]{
    {.mask = kVMask,
     .getter =
         [](const cat048::FlightLevel &record) { return static_cast<std::uint16_t>(record.v); }},
    {.mask = kGMask,
     .getter =
         [](const cat048::FlightLevel &record) { return static_cast<std::uint16_t>(record.g); }},
    {.mask = kFlightLevelMask, .getter = [](const cat048::FlightLevel &record) -> std::uint16_t {
         const auto raw =
             static_cast<std::int32_t>(std::round(record.flight_level_ft / kFeetPerFlightLevelLsb));
         return static_cast<std::uint16_t>(raw) & kFlightLevelMask;
     }}};

} // namespace

bool decodeI048_090(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
    try {
        const auto raw = static_cast<std::uint16_t>(reader.readUnsignedBE(kDataSize));
        cat048::FlightLevel flight_level;
        setCategoryField(kFlightLevelSetter, flight_level, raw);
        record.flight_level = flight_level;
        return true;
    } catch (const std::out_of_range &error) {
        std::cerr << "Decoding error: " << error.what() << '\n';
        return false;
    }
}

void encodeI048_090(const cat048::FlightLevel &flight_level, std::vector<std::byte> &output) {
    const auto raw = getCategoryField<std::uint16_t>(kFlightLevelGetter, flight_level);
    output.push_back(static_cast<std::byte>((raw >> core::kOctetBits) & core::kOctetMask));
    output.push_back(static_cast<std::byte>(raw & core::kOctetMask));
}

} // namespace asterix::decoder
