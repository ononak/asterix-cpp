#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr double kFeetPerFlightLevelLsb = 25.0;
} // namespace

TEST(I048090Test, EncodesAndRoundTripsKnownNegativeFlightLevel) {
    const cat048::FlightLevel original{.flight_level_ft = -125.0, .v = true, .g = true};
    std::vector<std::byte> output;

    encodeI048_090(original, output);
    const std::vector expected{std::byte{0xFF}, std::byte{0xFB}};
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{output};
    cat048::Cat048Record decoded;
    ASSERT_TRUE(decodeI048_090(reader, decoded));
    ASSERT_TRUE(decoded.flight_level);
    EXPECT_DOUBLE_EQ(decoded.flight_level->flight_level_ft, original.flight_level_ft);
    EXPECT_EQ(decoded.flight_level->v, original.v);
    EXPECT_EQ(decoded.flight_level->g, original.g);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_090(*decoded.flight_level, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(I048090Test, RoundTripsSignedFlightLevelBounds) {
    constexpr std::array flight_levels_ft{-8192 * kFeetPerFlightLevelLsb,
                                          8191 * kFeetPerFlightLevelLsb};
    for (const auto flight_level_ft : flight_levels_ft) {
        std::vector<std::byte> output;
        encodeI048_090({.flight_level_ft = flight_level_ft}, output);

        core::AsterixStreamReader reader{output};
        cat048::Cat048Record decoded;
        ASSERT_TRUE(decodeI048_090(reader, decoded));
        ASSERT_TRUE(decoded.flight_level);
        EXPECT_DOUBLE_EQ(decoded.flight_level->flight_level_ft, flight_level_ft);
    }
}

TEST(I048090Test, LeavesRecordUnchangedWhenInputIsTruncated) {
    const std::array bytes{std::byte{0xFF}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;
    record.flight_level = cat048::FlightLevel{.flight_level_ft = 100.0, .v = true, .g = false};

    EXPECT_FALSE(decodeI048_090(reader, record));
    ASSERT_TRUE(record.flight_level);
    EXPECT_DOUBLE_EQ(record.flight_level->flight_level_ft, 100.0);
    EXPECT_TRUE(record.flight_level->v);
    EXPECT_FALSE(record.flight_level->g);
    EXPECT_EQ(reader.offset(), 0U);
}

} // namespace asterix::decoder
