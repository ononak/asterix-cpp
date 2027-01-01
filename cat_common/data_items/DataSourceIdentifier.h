#ifndef CAT_COMMON_DATA_ITEMS_DATASOURCEIDENTIFIER_H
#define CAT_COMMON_DATA_ITEMS_DATASOURCEIDENTIFIER_H

#include "cat_common/Types.h"

#include <cstddef>
#include <vector>

namespace asterix::core {
class BufferReader;
}

namespace asterix::cat_common::data_items {

constexpr std::size_t kDsiByteSize = 2;

[[nodiscard]] Dsi decodeDsi(core::BufferReader &reader);

void encodeDsi(const Dsi &dsi, std::vector<std::byte> &output);

} // namespace asterix::cat_common::data_items

#endif // CAT_COMMON_DATA_ITEMS_DATASOURCEIDENTIFIER_H
