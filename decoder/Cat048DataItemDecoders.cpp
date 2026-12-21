#include "decoder/Cat048DataItemDecoders.h"

#include "cat048/Cat48Record.h"
#include "core/AsterixStreamReader.h"
#include "decoder/CommonDataItemDecoders.h"

#include <iostream>
#include <stdexcept>

namespace asterix {
namespace decoder {

bool decodeI048_010(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
    try {
        record.dsi = decodeDataSourceIdentifier(reader);
    } catch (const std::out_of_range &e) {
        std::cerr << e.what() << '\n';
        return false;
    }

    return true;
}

bool decodeI048_020(core::AsterixStreamReader &, cat048::Cat48Record &) {
    std::cerr << "I048/020 decoder is not implemented\n";
    return false;
}

} // namespace decoder
} // namespace asterix
