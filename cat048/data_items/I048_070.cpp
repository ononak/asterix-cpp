#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::uint16_t kVMask = 0x8000;
constexpr std::uint16_t kGMask = 0x4000;
constexpr std::uint16_t kLMask = 0x2000;
constexpr std::uint16_t kCodeMask = 0x0FFF;

constexpr std::uint8_t kMode3ADataSize = 2;

constexpr DataItemSetter<cat048::Mode3ACode, std::uint16_t> kMode3ASetter[]{
    {.mask = kCodeMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.code = value; }},
    {.mask = kVMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.v = value; }},
    {.mask = kGMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.g = value; }},
    {.mask = kLMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.l = value; }}};

constexpr DataItemGetter<cat048::Mode3ACode, std::uint16_t> kMode3AGetter[]{
    {.mask = kCodeMask, .getter = [](const cat048::Mode3ACode &record) { return record.code; }},
    {.mask = kVMask,
     .getter =
         [](const cat048::Mode3ACode &record) { return static_cast<std::uint16_t>(record.v); }},
    {.mask = kGMask,
     .getter =
         [](const cat048::Mode3ACode &record) { return static_cast<std::uint16_t>(record.g); }},
    {.mask = kLMask, .getter = [](const cat048::Mode3ACode &record) {
         return static_cast<std::uint16_t>(record.l);
     }}};

} // namespace

bool decodeI048_070(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
    try {
        const auto mode3a_raw = static_cast<std::uint16_t>(reader.readUnsignedBE(kMode3ADataSize));
        setCategoryField(kMode3ASetter, record.mode_3a_code.emplace(), mode3a_raw);
        return true;
    } catch (const std::out_of_range &error) {
        std::cerr << "Decoding error: " << error.what() << '\n';
        return false;
    }
}

void encodeI048_070(const cat048::Mode3ACode &mode_3a_code, std::vector<std::byte> &output) {
    const auto mode3a_raw = getCategoryField<std::uint16_t>(kMode3AGetter, mode_3a_code);

    output.push_back(static_cast<std::byte>((mode3a_raw >> core::kOctetBits) & core::kOctetMask));
    output.push_back(static_cast<std::byte>(mode3a_raw & core::kOctetMask));
}

} // namespace asterix::decoder
