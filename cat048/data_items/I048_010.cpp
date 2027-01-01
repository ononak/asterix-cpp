#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat_common/data_items/DataSourceIdentifier.h"
#include "core/BufferReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix {
namespace data_items {

bool readI048_010(core::BufferReader &reader, cat048::Cat048TargetReport &record) {
    try {
        record.dsi = cat_common::data_items::readDsi(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI048_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output) {
    cat_common::data_items::writeDsi(dsi, output);
}

} // namespace data_items
} // namespace asterix
