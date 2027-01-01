#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat_common/Types.h"
#include "cat_common/data_items/DataSourceIdentifier.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

bool readI034_010(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {
    try {
        record.dsi = cat_common::data_items::readDsi(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI034_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output) {
    cat_common::data_items::writeDsi(dsi, output);
}

} // namespace asterix::data_items
