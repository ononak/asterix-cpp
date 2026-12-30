#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace asterix::decoder {

TEST(I048200Test, EncodesAndRoundTripsKnownVelocities) {
    struct TestCase {
        cat048::CalculatedTrackVelocityInPolarCoordinates velocity;
        std::vector<std::byte> bytes;
    };
    const std::array cases{
        TestCase{{.groundspeed_m_per_s = 0.0, .heading_degrees = 0.0},
                 {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{{.groundspeed_m_per_s = 0.113037109375, .heading_degrees = 45.0},
                 {std::byte{0x00}, std::byte{0x01}, std::byte{0x20}, std::byte{0x00}}},
        TestCase{{.groundspeed_m_per_s = 1852.0, .heading_degrees = 270.0},
                 {std::byte{0x40}, std::byte{0x00}, std::byte{0xC0}, std::byte{0x00}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.velocity.groundspeed_m_per_s);
        std::vector<std::byte> output;
        encodeI048_200(test_case.velocity, output);
        EXPECT_EQ(output, test_case.bytes);

        core::AsterixStreamReader reader{test_case.bytes};
        cat048::Cat048Record record;
        ASSERT_TRUE(decodeI048_200(reader, record));
        ASSERT_TRUE(record.calculated_track_velocity_in_polar_coordinates);
        const auto &decoded = *record.calculated_track_velocity_in_polar_coordinates;
        EXPECT_DOUBLE_EQ(decoded.groundspeed_m_per_s, test_case.velocity.groundspeed_m_per_s);
        EXPECT_DOUBLE_EQ(decoded.heading_degrees, test_case.velocity.heading_degrees);
        EXPECT_EQ(reader.remaining(), 0U);

        std::vector<std::byte> reencoded;
        encodeI048_200(decoded, reencoded);
        EXPECT_EQ(reencoded, test_case.bytes);
    }
}

TEST(I048200Test, EncodingKeepsLowTwoBytesOfRawValues) {
    const cat048::CalculatedTrackVelocityInPolarCoordinates velocity{.groundspeed_m_per_s = 7408.0,
                                                                     .heading_degrees = 360.0};
    std::vector<std::byte> output;
    encodeI048_200(velocity, output);

    const std::vector expected{std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}};
    EXPECT_EQ(output, expected);
}

TEST(I048200Test, ReturnsFalseForTruncatedInput) {
    const std::array bytes{std::byte{0x40}, std::byte{0x00}, std::byte{0xC0}, std::byte{0x00}};

    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::AsterixStreamReader reader{std::span{bytes}.first(length)};
        cat048::Cat048Record record;
        EXPECT_FALSE(decodeI048_200(reader, record));
    }
}

} // namespace asterix::decoder
