#ifndef MODEL_TYPES_H
#define MODEL_TYPES_H

#include <cstdint>

namespace asterix::model {

struct DataSourceIdentifier {
    std::uint8_t sac = 0;
    std::uint8_t sic = 0;
};

} // namespace asterix::model

#endif // MODEL_TYPES_H
