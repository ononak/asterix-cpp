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

TEST(I034090Test, DecodesKnownBytes) {
    const std::array bytes{std::byte{0x80}, std::byte{0x7F}};
    core::BufferReader reader{bytes};
    cat034::Cat034ServiceMessageRecord record;

    ASSERT_TRUE(readI034_090(reader, record));
    ASSERT_TRUE(record.collimation_error);
    EXPECT_DOUBLE_EQ(record.collimation_error->range_error_m, -1852.0);
    EXPECT_NEAR(record.collimation_error->azimuth_error_degrees, 127.0 * 360.0 / 16384.0, 1e-12);
    EXPECT_EQ(reader.remaining(), 0U);
}

TEST(I034090Test, EncodesAndRoundTripsCollimationError) {
    struct TestCase {
        cat034::CollimationError error;
        std::byte range_byte;
        std::byte azimuth_byte;
    };
    const std::array cases{
        TestCase{{0.0, 0.0}, std::byte{0x00}, std::byte{0x00}},
        TestCase{{1852.0 / 128.0, 360.0 / 16384.0}, std::byte{0x01}, std::byte{0x01}},
        TestCase{{-1852.0, -360.0 * 128.0 / 16384.0}, std::byte{0x80}, std::byte{0x80}},
    };

    for (const auto &test_case : cases) {
        std::vector output{std::byte{0xAA}};
        writeI034_090(test_case.error, output);
        const std::vector expected{std::byte{0xAA}, test_case.range_byte, test_case.azimuth_byte};
        EXPECT_EQ(output, expected);

        core::BufferReader reader{std::span{output}.subspan(1)};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_090(reader, record));
        ASSERT_TRUE(record.collimation_error);
        EXPECT_NEAR(record.collimation_error->range_error_m, test_case.error.range_error_m,
                    1852.0 / 128.0);
        EXPECT_NEAR(record.collimation_error->azimuth_error_degrees,
                    test_case.error.azimuth_error_degrees, 360.0 / 16384.0);
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034090Test, RejectsTruncatedInputWithoutChangingRecord) {
    const std::array bytes{std::byte{0x12}, std::byte{0x34}};
    for (std::size_t length = 0; length < bytes.size(); ++length) {
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        record.collimation_error =
            cat034::CollimationError{.range_error_m = 100.0, .azimuth_error_degrees = 1.0};

        EXPECT_FALSE(readI034_090(reader, record));
        ASSERT_TRUE(record.collimation_error);
        EXPECT_DOUBLE_EQ(record.collimation_error->range_error_m, 100.0);
        EXPECT_DOUBLE_EQ(record.collimation_error->azimuth_error_degrees, 1.0);
        EXPECT_EQ(reader.offset(), 0U);
    }
}

} // namespace asterix::data_items
