#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"

#include <bit>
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

constexpr std::uint8_t kMode2DataSize = 2;

constexpr DataItemSetter<cat048::Mode2Code, std::uint16_t> kMode2Setter[]{
    {.mask = kCodeMask,
     .setter = [](cat048::Mode2Code &record, std::uint16_t value) { record.code = value; }},
    {.mask = kVMask,
     .setter = [](cat048::Mode2Code &record, std::uint16_t value) { record.v = value; }},
    {.mask = kGMask,
     .setter = [](cat048::Mode2Code &record, std::uint16_t value) { record.g = value; }},
    {.mask = kLMask,
     .setter = [](cat048::Mode2Code &record, std::uint16_t value) { record.l = value; }}};

} // namespace

bool decodeI048_050(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {

    try {
        auto mode2raw = static_cast<std::uint16_t>(reader.readUnsignedBE(kMode2DataSize));
        setCategoryField(kMode2Setter, record.mode_2_code.emplace(), mode2raw);

        return true;
    } catch (const std::out_of_range &error) {
        std::cerr << "Decoding error: " << error.what() << std::endl;
        return false;
    }
}

void encodeI048_050(const cat048::Mode2Code &mode, std::vector<std::byte> &data) {
    if (mode.code > kCodeMask) {
        throw std::out_of_range("Mode-2 code does not fit its 12-bit field");
    }

    std::uint16_t mode2raw = 0;
    mode2raw = static_cast<std::uint16_t>((mode.code & kCodeMask) |
                                          ((mode.v << std::countr_zero(kVMask)) & kVMask) |
                                          ((mode.g << std::countr_zero(kGMask)) & kGMask) |
                                          ((mode.l << std::countr_zero(kLMask)) & kLMask));

    data.push_back(static_cast<std::byte>((mode2raw >> core::kOctetBits) & core::kOctetMask));
    data.push_back(static_cast<std::byte>(mode2raw & core::kOctetMask));
}

} // namespace asterix::decoder
