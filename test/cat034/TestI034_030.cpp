#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat_common/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace asterix::data_items {

TEST(I034030Test, EncodesAndRoundTripsTimeOfDay) {
    struct TestCase {
        double seconds_since_midnight;
        std::array<std::byte, 3> bytes;
    };
    const std::array cases{
        TestCase{0.0, {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{1.5, {std::byte{0x00}, std::byte{0x00}, std::byte{0xC0}}},
        TestCase{86399.9921875, {std::byte{0xA8}, std::byte{0xBF}, std::byte{0xFF}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.seconds_since_midnight);
        std::vector output{std::byte{0xAA}};
        writeI034_030(cat_common::TimeOfDay{test_case.seconds_since_midnight}, output);
        const std::vector expected{std::byte{0xAA}, test_case.bytes[0], test_case.bytes[1],
                                   test_case.bytes[2]};
        ASSERT_EQ(output, expected);

        core::BufferReader reader{std::span{output}.subspan(1)};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_030(reader, record));
        ASSERT_TRUE(record.time_of_day);
        EXPECT_DOUBLE_EQ(record.time_of_day->seconds_since_midnight,
                         test_case.seconds_since_midnight);
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034030Test, ReturnsFalseAndPreservesRecordForTruncatedInput) {
    const std::array bytes{std::byte{0x01}, std::byte{0x02}};
    for (std::size_t length = 0; length <= bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        record.time_of_day = cat_common::TimeOfDay{42.0};

        EXPECT_FALSE(readI034_030(reader, record));
        EXPECT_EQ(reader.offset(), 0U);
        ASSERT_TRUE(record.time_of_day);
        EXPECT_DOUBLE_EQ(record.time_of_day->seconds_since_midnight, 42.0);
    }
}

} // namespace asterix::data_items
