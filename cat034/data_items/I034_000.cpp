#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034Record.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::size_t kMessageTypeSize = 1;
} // unnamed namespace

[[nodiscard]] bool decodeI034_000(core::AsterixStreamReader &reader, cat034::Cat034Record &record) {
    try {
        record.message_type =
            static_cast<cat034::MessageType>(reader.readUnsignedBE(kMessageTypeSize));
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void encodeI034_000(cat034::MessageType message_type, std::vector<std::byte> &output) {
    output.push_back(static_cast<std::byte>(message_type));
}

} // namespace asterix::decoder
