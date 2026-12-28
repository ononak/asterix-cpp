#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034Record.h"
#include "cat_common/Types.h"
#include "cat_common/data_items/DataSourceIdentifier.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

bool decodeI034_010(core::AsterixStreamReader &reader, cat034::Cat034Record &record) {
    try {
        record.dsi = cat_common::data_items::decodeDsi(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void encodeI034_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output) {
    cat_common::data_items::encodeDsi(dsi, output);
}

} // namespace asterix::decoder
