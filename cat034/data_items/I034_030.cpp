#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034Record.h"
#include "cat_common/Types.h"
#include "cat_common/data_items/TimeOfDay.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

bool decodeI034_030(core::AsterixStreamReader &reader, cat034::Cat034Record &record) {
    try {
        record.time_of_day = cat_common::data_items::decodeTimeOfDay(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

void encodeI034_030(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output) {
    cat_common::data_items::encodeTimeOfDay(time_of_day, output);
}

} // namespace asterix::decoder
