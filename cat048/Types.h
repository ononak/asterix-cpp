#ifndef CAT048_TYPES_H
#define CAT048_TYPES_H

#include <cstdint>

namespace asterix {
namespace cat048 {

struct DataSourceIdentifier {
    uint8_t sac;
    uint8_t sic;
};

} // namespace cat048
} // namespace asterix

#endif // CAT048_TYPES_H