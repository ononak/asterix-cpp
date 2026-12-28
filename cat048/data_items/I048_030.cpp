#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::uint8_t kCodeMMask = 0xFE;
constexpr std::uint8_t kMaxCodeValue = 37;
} // namespace

cat048::WarningErrorConditions decodeWarningErrorConditions(core::AsterixStreamReader &reader) {
    cat048::WarningErrorConditions wec;

    bool extended = true;
    while (extended) {
        const auto octet = reader.readUnsignedBE(1);
        extended = octet & core::kFxMask;
        wec.codes.push_back(
            static_cast<std::uint8_t>((octet & kCodeMMask) >> std::countr_zero(kCodeMMask)));
    }

    return wec;
}

void encodeWarningErrorConditions(const cat048::WarningErrorConditions &wec,
                                  std::vector<std::byte> &buffer) {
    auto count = 0;
    auto shift = std::countr_zero(kCodeMMask);

    for (std::size_t i = 0; i < wec.codes.size(); ++i) {
        auto code = wec.codes[i];
        if (code > 0 && code <= kMaxCodeValue) {
            buffer.push_back(static_cast<std::byte>((code << shift) & kCodeMMask));

            if (i < wec.codes.size() - 1) {
                buffer.back() |= static_cast<std::byte>(core::kFxMask);
            }
            count++;
        }
    }
    if (count > 0) {
        buffer.back() &= static_cast<std::byte>(kCodeMMask);
    }
}

bool decodeI048_030(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        const auto decoded_data = decodeWarningErrorConditions(reader);
        record.warning_error_conditions = decoded_data;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    } catch (const std::invalid_argument &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void encodeI048_030(const cat048::WarningErrorConditions &conditions,
                    std::vector<std::byte> &buffer) {
    encodeWarningErrorConditions(conditions, buffer);
}

} // namespace asterix::decoder
