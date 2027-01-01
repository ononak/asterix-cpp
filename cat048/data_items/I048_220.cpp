#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"
#include "core/WireFormat.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::size_t kFieldSize = 3;
} // namespace

bool readI048_220(core::BufferReader &reader, cat048::Cat048TargetReport &record) {
    try {
        auto address = reader.readUnsignedBE(kFieldSize);
        record.aircraft_address = address;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void writeI048_220(const cat048::AircraftAddress &aircraft_address,
                   std::vector<std::byte> &output) {
    output.push_back(static_cast<std::byte>(aircraft_address >> 2 * core::kOctetBits));
    output.push_back(static_cast<std::byte>(aircraft_address >> core::kOctetBits));
    output.push_back(static_cast<std::byte>(aircraft_address));
}

} // namespace asterix::data_items
