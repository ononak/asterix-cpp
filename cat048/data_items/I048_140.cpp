#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat_common/data_items/TimeOfDay.h"
#include "core/BufferReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

bool readI048_140(core::BufferReader &reader, cat048::Cat048TargetReport &record) {
    try {
        record.time_of_day = cat_common::data_items::readTimeOfDay(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << "Decoding error: " << error.what() << '\n';
        return false;
    }
    return true;
}

void writeI048_140(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output) {
    cat_common::data_items::writeTimeOfDay(time_of_day, output);
}

} // namespace asterix::data_items
