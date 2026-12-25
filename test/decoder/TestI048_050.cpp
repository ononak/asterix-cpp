#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

TEST(I048050Test, RoundTripsMode2Code) {
    const cat048::Mode2Code original{.code = 0x02AB, .v = true, .g = true, .l = true};
    std::vector<std::byte> output;

    encodeI048_050(original, output);
    const std::vector expected{std::byte{0xE2}, std::byte{0xAB}};
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{output};
    cat048::Cat48Record decoded;
    ASSERT_TRUE(decodeI048_050(reader, decoded));
    ASSERT_TRUE(decoded.mode_2_code);
    EXPECT_EQ(decoded.mode_2_code->code, original.code);
    EXPECT_EQ(decoded.mode_2_code->v, original.v);
    EXPECT_EQ(decoded.mode_2_code->g, original.g);
    EXPECT_EQ(decoded.mode_2_code->l, original.l);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_050(*decoded.mode_2_code, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(I048050Test, RejectsMode2CodeOutsideTwelveBitRangeWithoutChangingOutput) {
    cat048::Mode2Code mode;
    mode.code = 0x1000;
    std::vector<std::byte> output{std::byte{0xAA}};

    EXPECT_THROW(encodeI048_050(mode, output), std::out_of_range);
    EXPECT_EQ(output, std::vector{std::byte{0xAA}});
}

} // namespace asterix::decoder
