#ifndef CAT_COMMON_DATA_ITEMS_TYPES_H
#define CAT_COMMON_DATA_ITEMS_TYPES_H

#include <cstdint>

namespace asterix::cat_common {

struct Dsi {
    std::uint8_t sac = 0;
    std::uint8_t sic = 0;
};

struct TimeOfDay {
    double seconds_since_midnight = 0.0;
};

} // namespace asterix::cat_common

#endif // CAT_COMMON_DATA_ITEMS_TYPES_H
