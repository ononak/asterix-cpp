#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::size_t kFieldSize = 3;
} // namespace

bool decodeI048_220(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        auto address = reader.readUnsignedBE(kFieldSize);
        record.aircraft_address.emplace();
        record.aircraft_address->address = address;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void encodeI048_220(const cat048::AircraftAddress &aircraft_address,
                    std::vector<std::byte> &output) {
    output.push_back(static_cast<std::byte>(aircraft_address.address >> 2 * core::kOctetBits));
    output.push_back(static_cast<std::byte>(aircraft_address.address >> core::kOctetBits));
    output.push_back(static_cast<std::byte>(aircraft_address.address));
}

} // namespace asterix::decoder
