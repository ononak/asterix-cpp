#include "core/AsterixStreamReader.h"
#include "decoder/CommonDataItemDecoders.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>

namespace asterix::decoder {

TEST(CommonDataItemDecodersTest, DecodesDataSourceIdentifier) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};

    const auto dsi = decodeDataSourceIdentifier(reader);

    EXPECT_EQ(dsi.sac, 0x05);
    EXPECT_EQ(dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

} // namespace asterix::decoder
