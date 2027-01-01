#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::uint8_t kRepDataSize = 1;
constexpr std::uint8_t kCounterDataSize = 2;
constexpr std::uint16_t kTypeMask = 0xF800;
constexpr std::uint16_t kCounterMask = 0x07FF;
} // namespace

bool readI034_070(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {
    try {
        const auto rep_count = static_cast<std::uint8_t>(reader.readUnsignedBE(kRepDataSize));
        std::vector<cat034::MessageCountValue> message_count_values;
        message_count_values.reserve(rep_count);
        for (std::uint8_t i = 0; i < rep_count; ++i) {
            const auto type_and_counter =
                static_cast<std::uint16_t>(reader.readUnsignedBE(kCounterDataSize));
            const auto type_value = core::extractBits(type_and_counter, kTypeMask);
            const auto counter = core::extractBits(type_and_counter, kCounterMask);
            if (type_value >
                static_cast<std::uint16_t>(cat034::MessageCounterType::ModeSFruitPerSector)) {
                throw std::invalid_argument("Unsupported I034/070 message counter type");
            }
            message_count_values.push_back({static_cast<cat034::MessageCounterType>(type_value),
                                            static_cast<std::uint16_t>(counter)});
        }
        record.message_count_values = std::move(message_count_values);
    } catch (const std::out_of_range &error) {
        std::cerr << "Error decoding I034/070: " << error.what() << '\n';
        return false;
    } catch (const std::invalid_argument &error) {
        std::cerr << "Error decoding I034/070: " << error.what() << '\n';
        return false;
    }
    return true;
}

void writeI034_070(const std::vector<cat034::MessageCountValue> &message_count_values,
                   std::vector<std::byte> &output) {
    const auto rep_count = std::min(message_count_values.size(),
                                    std::size_t{std::numeric_limits<std::uint8_t>::max()});
    output.push_back(static_cast<std::byte>(rep_count));
    for (std::size_t i = 0; i < rep_count; ++i) {
        const auto &value = message_count_values[i];
        const auto type_value = static_cast<std::uint16_t>(value.type);
        const auto type_and_counter = static_cast<std::uint16_t>(
            (type_value << std::countr_zero(kTypeMask)) | (value.count & kCounterMask));
        const auto bytes = core::asBytes(type_and_counter);
        for (const auto byte : bytes) {
            output.push_back(byte);
        }
    }
}

} // namespace asterix::data_items
