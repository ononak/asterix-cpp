#include "cat_common/data_items/DataSourceIdentifier.h"
#include "core/AsterixStreamReader.h"
#include "core/Types.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::cat_common::data_items {

TEST(DataSourceIdentifierTest, DecodesDataSourceIdentifier) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};

    const auto dsi = decodeDsi(reader);

    EXPECT_EQ(dsi.sac, 0x05);
    EXPECT_EQ(dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

TEST(DataSourceIdentifierTest, AppendsEncodedDsiToOutput) {
    std::vector<std::byte> output{std::byte{0x42}};
    encodeDsi({0x00, 0xFF}, output);

    const std::vector expected{std::byte{0x42}, std::byte{0x00}, std::byte{0xFF}};
    EXPECT_EQ(output, expected);
}

TEST(DataSourceIdentifierTest, RoundTripsDsi) {
    const core::Dsi original{0x05, 0x0A};
    std::vector<std::byte> output;
    encodeDsi(original, output);

    core::AsterixStreamReader reader{output};
    const auto decoded = decodeDsi(reader);
    EXPECT_EQ(decoded.sac, original.sac);
    EXPECT_EQ(decoded.sic, original.sic);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeDsi(decoded, reencoded);
    EXPECT_EQ(reencoded, output);
}

} // namespace asterix::cat_common::data_items
