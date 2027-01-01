#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat_common/Types.h"
#include "cat_common/data_items/TimeOfDay.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

bool readI034_030(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {
    try {
        record.time_of_day = cat_common::data_items::readTimeOfDay(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void writeI034_030(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output) {
    cat_common::data_items::writeTimeOfDay(time_of_day, output);
}

} // namespace asterix::data_items
