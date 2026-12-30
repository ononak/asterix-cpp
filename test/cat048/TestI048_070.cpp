#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <vector>

namespace asterix::decoder {

TEST(I048070Test, RoundTripsMode3ACode) {
    const cat048::Mode3ACode original{.code = 0x02AB, .v = true, .g = true, .l = true};
    std::vector<std::byte> output;

    encodeI048_070(original, output);
    const std::vector expected{std::byte{0xE2}, std::byte{0xAB}};
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{output};
    cat048::Cat048Record decoded;
    ASSERT_TRUE(decodeI048_070(reader, decoded));
    ASSERT_TRUE(decoded.mode_3a_code);
    EXPECT_EQ(decoded.mode_3a_code->code, original.code);
    EXPECT_EQ(decoded.mode_3a_code->v, original.v);
    EXPECT_EQ(decoded.mode_3a_code->g, original.g);
    EXPECT_EQ(decoded.mode_3a_code->l, original.l);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_070(*decoded.mode_3a_code, reencoded);
    EXPECT_EQ(reencoded, output);
}

} // namespace asterix::decoder
