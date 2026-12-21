#include "cat048/Cat48Record.h"
#include "core/AsterixStreamReader.h"
#include "decoder/Cat048DataItemDecoders.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>

namespace asterix::decoder {

TEST(Cat048DataItemDecodersTest, DecodesI048010) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;

    EXPECT_TRUE(decodeI048_010(reader, record));

    EXPECT_EQ(record.dsi.sac, 0x05);
    EXPECT_EQ(record.dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

TEST(Cat048DataItemDecodersTest, LeavesRecordUnchangedWhenI048010InputIsTruncated) {
    const std::array bytes{std::byte{0x05}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;
    record.dsi = {0xAA, 0xBB};

    EXPECT_FALSE(decodeI048_010(reader, record));

    EXPECT_EQ(record.dsi.sac, 0xAA);
    EXPECT_EQ(record.dsi.sic, 0xBB);
}

} // namespace asterix::decoder
