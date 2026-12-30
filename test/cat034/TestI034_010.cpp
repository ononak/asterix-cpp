#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034Record.h"
#include "cat_common/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace asterix::decoder {

TEST(I034010Test, DecodesDataSourceIdentifier) {
    const std::array bytes{std::byte{0x01}, std::byte{0x02}};
    core::AsterixStreamReader reader{bytes};
    cat034::Cat034Record record;

    ASSERT_TRUE(decodeI034_010(reader, record));
    EXPECT_EQ(record.dsi.sac, 1);
    EXPECT_EQ(record.dsi.sic, 2);
    EXPECT_EQ(reader.remaining(), 0U);
}

TEST(I034010Test, ReturnsFalseForTruncatedInput) {
    const std::array bytes{std::byte{0x01}};
    core::AsterixStreamReader reader{bytes};
    cat034::Cat034Record record;

    EXPECT_FALSE(decodeI034_010(reader, record));
}

TEST(I034010Test, EncodesAndRoundTripsDataSourceIdentifier) {
    const cat_common::Dsi dsi{0x12, 0xE4};
    std::vector output{std::byte{0xAA}};
    encodeI034_010(dsi, output);
    ASSERT_EQ(output, (std::vector{std::byte{0xAA}, std::byte{0x12}, std::byte{0xE4}}));

    core::AsterixStreamReader reader{std::span{output}.subspan(1)};
    cat034::Cat034Record record;
    ASSERT_TRUE(decodeI034_010(reader, record));
    EXPECT_EQ(record.dsi.sac, dsi.sac);
    EXPECT_EQ(record.dsi.sic, dsi.sic);
    EXPECT_EQ(reader.remaining(), 0U);
}

} // namespace asterix::decoder
