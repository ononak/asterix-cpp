#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::decoder {

TEST(Cat048DataItemDecodersTest, DecodesI048010) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;

    EXPECT_TRUE(decodeI048_010(reader, record));

    EXPECT_EQ(record.dsi.sac, 0x05);
    EXPECT_EQ(record.dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

TEST(Cat048DataItemDecodersTest, LeavesRecordUnchangedWhenI048010InputIsTruncated) {
    const std::array bytes{std::byte{0x05}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;
    record.dsi = {0xAA, 0xBB};

    EXPECT_FALSE(decodeI048_010(reader, record));

    EXPECT_EQ(record.dsi.sac, 0xAA);
    EXPECT_EQ(record.dsi.sic, 0xBB);
}

TEST(Cat048DataItemEncodersTest, RoundTripsI048010) {
    cat048::Cat048Record original;
    original.dsi = {0x05, 0x0A};
    std::vector<std::byte> output;
    encodeI048_010(original.dsi, output);

    const std::vector expected{std::byte{0x05}, std::byte{0x0A}};
    ASSERT_EQ(output, expected);
    core::AsterixStreamReader reader{output};
    cat048::Cat048Record decoded;
    ASSERT_TRUE(decodeI048_010(reader, decoded));
    EXPECT_EQ(decoded.dsi.sac, original.dsi.sac);
    EXPECT_EQ(decoded.dsi.sic, original.dsi.sic);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_010(decoded.dsi, reencoded);
    EXPECT_EQ(reencoded, output);
}

} // namespace asterix::decoder
