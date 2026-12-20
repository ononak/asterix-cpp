#include "decoder/DataItem048010Decoder.h"

#include "cat048/Cat48Record.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace asterix {
namespace decoder {
namespace {

constexpr std::size_t kSicByteSize = 0x01;
constexpr std::size_t kSacByteSize = 0x01;

} // namespace

bool DataItem048010Decoder::decode(core::AsterixStreamReader &reader,
                                   core::CategoryRecord &record) {
    auto *cat48_record = dynamic_cast<cat048::Cat48Record *>(&record);

    if (!cat48_record) {
        std::cerr << "Failed to cast record to Cat48Record\n";
        return false;
    }

    try {
        cat48_record->dsi.sac = reader.readUnsignedBE(kSacByteSize);
        cat48_record->dsi.sic = reader.readUnsignedBE(kSicByteSize);
    } catch (const std::out_of_range &e) {
        std::cerr << e.what() << '\n';
        return false;
    }

    return true;
}

} // namespace decoder
} // namespace asterix