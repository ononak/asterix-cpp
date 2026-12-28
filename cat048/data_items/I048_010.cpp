#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat_common/data_items/DataSourceIdentifier.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix {
namespace decoder {

bool decodeI048_010(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        record.dsi = cat_common::data_items::decodeDsi(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void encodeI048_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output) {
    cat_common::data_items::encodeDsi(dsi, output);
}

} // namespace decoder
} // namespace asterix
