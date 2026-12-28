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

TEST(I048210Test, EncodesAndRoundTripsKnownTrackQualities) {
    struct TestCase {
        cat048::TrackQuality quality;
        std::vector<std::byte> bytes;
    };
    const std::array cases{
        TestCase{{.sigma_x_m = 0.0,
                  .sigma_y_m = 0.0,
                  .sigma_groundspeed_m_per_s = 0.0,
                  .sigma_heading_degrees = 0.0},
                 {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{{.sigma_x_m = 14.46875,
                  .sigma_y_m = 1852.0,
                  .sigma_groundspeed_m_per_s = 1.80859375,
                  .sigma_heading_degrees = 5.625},
                 {std::byte{0x01}, std::byte{0x80}, std::byte{0x10}, std::byte{0x40}}},
        TestCase{{.sigma_x_m = 3689.53125,
                  .sigma_y_m = 3689.53125,
                  .sigma_groundspeed_m_per_s = 28.824462890625,
                  .sigma_heading_degrees = 22.412109375},
                 {std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.quality.sigma_x_m);
        std::vector<std::byte> output;
        encodeI048_210(test_case.quality, output);
        EXPECT_EQ(output, test_case.bytes);

        core::AsterixStreamReader reader{test_case.bytes};
        cat048::Cat048Record record;
        ASSERT_TRUE(decodeI048_210(reader, record));
        ASSERT_TRUE(record.track_quality);
        const auto &decoded = *record.track_quality;
        EXPECT_DOUBLE_EQ(decoded.sigma_x_m, test_case.quality.sigma_x_m);
        EXPECT_DOUBLE_EQ(decoded.sigma_y_m, test_case.quality.sigma_y_m);
        EXPECT_DOUBLE_EQ(decoded.sigma_groundspeed_m_per_s,
                         test_case.quality.sigma_groundspeed_m_per_s);
        EXPECT_DOUBLE_EQ(decoded.sigma_heading_degrees, test_case.quality.sigma_heading_degrees);
        EXPECT_EQ(reader.remaining(), 0U);

        std::vector<std::byte> reencoded;
        encodeI048_210(decoded, reencoded);
        EXPECT_EQ(reencoded, test_case.bytes);
    }
}

TEST(I048210Test, ReturnsFalseForTruncatedInput) {
    const std::array bytes{std::byte{0x01}, std::byte{0x80}, std::byte{0x10}, std::byte{0x40}};

    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::AsterixStreamReader reader{std::span{bytes}.first(length)};
        cat048::Cat048Record record;
        EXPECT_FALSE(decodeI048_210(reader, record));
    }
}

} // namespace asterix::decoder
