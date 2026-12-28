#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"
#include "utils/IcaoCharacters.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::size_t kIdentificationDataSize = 6;
constexpr std::size_t kIdentificationCharacterCount = 8;
constexpr std::size_t kCharacterBits = 6;
constexpr std::uint64_t kCharacterMask = 0x3F;
} // namespace

bool decodeI048_240(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        const auto bytes = reader.readBytes(kIdentificationDataSize);
        std::uint64_t packed = 0;
        for (const auto byte : bytes) {
            packed = (packed << core::kOctetBits) | std::to_integer<std::uint8_t>(byte);
        }

        cat048::AircraftIdentification identification;
        for (std::size_t i = 0; i < kIdentificationCharacterCount; ++i) {
            const auto shift = (kIdentificationCharacterCount - 1 - i) * kCharacterBits;
            const auto code = static_cast<std::uint8_t>((packed >> shift) & kCharacterMask);
            identification.identification[i] = utils::decodeIcaoCharacter(code);
        }
        record.aircraft_identification = identification;
    } catch (const std::out_of_range &error) {
        std::cerr << "Failed to decode I048/240: " << error.what() << '\n';
        return false;
    } catch (const std::invalid_argument &error) {
        std::cerr << "Failed to decode I048/240: " << error.what() << '\n';
        return false;
    }
    return true;
}

void encodeI048_240(const cat048::AircraftIdentification &aircraft_identification,
                    std::vector<std::byte> &output) {
    std::uint64_t packed = 0;
    for (const auto character : aircraft_identification.identification) {
        packed = (packed << kCharacterBits) | utils::encodeIcaoCharacter(character);
    }

    std::array<std::byte, kIdentificationDataSize> bytes{};
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        const auto shift = (bytes.size() - 1 - i) * core::kOctetBits;
        bytes[i] = static_cast<std::byte>((packed >> shift) & core::kOctetMask);
    }
    output.insert(output.end(), bytes.begin(), bytes.end());
}

} // namespace asterix::decoder
