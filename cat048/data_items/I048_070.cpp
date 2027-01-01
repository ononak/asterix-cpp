#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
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
constexpr std::uint16_t kVMask = 0x8000;
constexpr std::uint16_t kGMask = 0x4000;
constexpr std::uint16_t kLMask = 0x2000;
constexpr std::uint16_t kCodeMask = 0x0FFF;

constexpr std::uint8_t kMode3ADataSize = 2;

constexpr core::DataItemSetter<cat048::Mode3ACode, std::uint16_t> kMode3ASetter[]{
    {.mask = kCodeMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.code = value; }},
    {.mask = kVMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.v = value; }},
    {.mask = kGMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.g = value; }},
    {.mask = kLMask,
     .setter = [](cat048::Mode3ACode &record, std::uint16_t value) { record.l = value; }}};

constexpr core::DataItemGetter<cat048::Mode3ACode, std::uint16_t> kMode3AGetter[]{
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

bool readI048_070(core::BufferReader &reader, cat048::Cat048TargetReport &record) {
    try {
        const auto mode3a_raw = static_cast<std::uint16_t>(reader.readUnsignedBE(kMode3ADataSize));
        core::setCategoryField(kMode3ASetter, record.mode_3a_code.emplace(), mode3a_raw);
        return true;
    } catch (const std::out_of_range &error) {
        std::cerr << "Decoding error: " << error.what() << '\n';
        return false;
    }
}

void writeI048_070(const cat048::Mode3ACode &mode_3a_code, std::vector<std::byte> &output) {
    const auto mode3a_raw = core::getCategoryField<std::uint16_t>(kMode3AGetter, mode_3a_code);

    const auto mode3a_bytes = core::asBytes(mode3a_raw);
    std::ranges::copy(mode3a_bytes, std::back_inserter(output));
}

} // namespace asterix::data_items
