#ifndef CORE_TYPES_H
#define CORE_TYPES_H

#include <cstdint>

namespace asterix::core {

struct DataSourceIdentifier {
    std::uint8_t sac = 0;
    std::uint8_t sic = 0;
};

} // namespace asterix::core

#endif // CORE_TYPES_H
