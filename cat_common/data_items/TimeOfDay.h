#ifndef CAT_COMMON_DATA_ITEMS_TIMEOFDAY_H
#define CAT_COMMON_DATA_ITEMS_TIMEOFDAY_H

#include "cat_common/Types.h"

#include <cstddef>
#include <vector>

namespace asterix::core {
class BufferReader;
}

namespace asterix::cat_common::data_items {

[[nodiscard]] TimeOfDay decodeTimeOfDay(core::BufferReader &reader);

void encodeTimeOfDay(const TimeOfDay &time_of_day, std::vector<std::byte> &output);

} // namespace asterix::cat_common::data_items

#endif // CAT_COMMON_DATA_ITEMS_TIMEOFDAY_H
