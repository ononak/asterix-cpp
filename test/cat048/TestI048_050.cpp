#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <vector>

namespace asterix::data_items {

TEST(I048050Test, RoundTripsMode2Code) {
    const cat048::Mode2Code original{.code = 0x02AB, .v = true, .g = true, .l = true};
    std::vector<std::byte> output;

    writeI048_050(original, output);
    const std::vector expected{std::byte{0xE2}, std::byte{0xAB}};
    EXPECT_EQ(output, expected);

    core::BufferReader reader{output};
    cat048::Cat048TargetReport decoded;
    ASSERT_TRUE(readI048_050(reader, decoded));
    ASSERT_TRUE(decoded.mode_2_code);
    EXPECT_EQ(decoded.mode_2_code->code, original.code);
    EXPECT_EQ(decoded.mode_2_code->v, original.v);
    EXPECT_EQ(decoded.mode_2_code->g, original.g);
    EXPECT_EQ(decoded.mode_2_code->l, original.l);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    writeI048_050(*decoded.mode_2_code, reencoded);
    EXPECT_EQ(reencoded, output);
}

} // namespace asterix::data_items
