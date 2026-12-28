#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat_common/data_items/TimeOfDay.h"
#include "core/AsterixStreamReader.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

bool decodeI048_140(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
    try {
        record.time_of_day = cat_common::data_items::decodeTimeOfDay(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << "Decoding error: " << error.what() << '\n';
        return false;
    }
    return true;
}

void encodeI048_140(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output) {
    cat_common::data_items::encodeTimeOfDay(time_of_day, output);
}

} // namespace asterix::decoder
