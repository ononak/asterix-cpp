#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace asterix::data_items {

TEST(I034120Test, EncodesAndRoundTripsKnownPositions) {
    constexpr double kDegreesPerLsb = 180.0 / 8388608.0;
    struct TestCase {
        cat034::DataSourcePosition position;
        std::array<std::byte, 8> bytes;
    };
    const std::array cases{
        TestCase{{0.0, 0.0, 0.0},
                 {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
                  std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{{1.0, kDegreesPerLsb, -kDegreesPerLsb},
                 {std::byte{0x00}, std::byte{0x01}, std::byte{0x00}, std::byte{0x00},
                  std::byte{0x01}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}}},
        TestCase{{-5.0, -90.0, -180.0},
                 {std::byte{0xFF}, std::byte{0xFB}, std::byte{0xC0}, std::byte{0x00},
                  std::byte{0x00}, std::byte{0x80}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{{32767.0, 90.0, 180.0 - kDegreesPerLsb},
                 {std::byte{0x7F}, std::byte{0xFF}, std::byte{0x40}, std::byte{0x00},
                  std::byte{0x00}, std::byte{0x7F}, std::byte{0xFF}, std::byte{0xFF}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.position.height_m);
        std::vector output{std::byte{0xAA}};
        writeI034_120(test_case.position, output);
        std::vector expected{std::byte{0xAA}};
        expected.insert(expected.end(), test_case.bytes.begin(), test_case.bytes.end());
        ASSERT_EQ(output, expected);

        core::BufferReader reader{test_case.bytes};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_120(reader, record));
        ASSERT_TRUE(record.data_source_position);
        EXPECT_DOUBLE_EQ(record.data_source_position->height_m, test_case.position.height_m);
        EXPECT_DOUBLE_EQ(record.data_source_position->latitude_degrees,
                         test_case.position.latitude_degrees);
        EXPECT_DOUBLE_EQ(record.data_source_position->longitude_degrees,
                         test_case.position.longitude_degrees);
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034120Test, EncodingRoundsToNearestUnit) {
    constexpr double kDegreesPerLsb = 180.0 / 8388608.0;
    std::vector<std::byte> output;
    writeI034_120({100.6, 1.6 * kDegreesPerLsb, -1.6 * kDegreesPerLsb}, output);
    const std::vector expected{std::byte{0x00}, std::byte{0x65}, std::byte{0x00}, std::byte{0x00},
                               std::byte{0x02}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFE}};
    EXPECT_EQ(output, expected);
}

TEST(I034120Test, ReturnsFalseForTruncatedInput) {
    const std::array<std::byte, 8> bytes{};
    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        EXPECT_FALSE(readI034_120(reader, record));
    }
}

} // namespace asterix::data_items
