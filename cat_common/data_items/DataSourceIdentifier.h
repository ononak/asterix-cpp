#ifndef CAT_COMMON_DATA_ITEMS_DATASOURCEIDENTIFIER_H
#define CAT_COMMON_DATA_ITEMS_DATASOURCEIDENTIFIER_H

#include "core/Types.h"

#include <cstddef>
#include <vector>

namespace asterix::core {
class AsterixStreamReader;
}

namespace asterix::cat_common::data_items {

constexpr std::size_t kDsiByteSize = 2;

[[nodiscard]] core::Dsi decodeDsi(core::AsterixStreamReader &reader);

void encodeDsi(const core::Dsi &dsi, std::vector<std::byte> &output);

} // namespace asterix::cat_common::data_items

#endif // CAT_COMMON_DATA_ITEMS_DATASOURCEIDENTIFIER_H
