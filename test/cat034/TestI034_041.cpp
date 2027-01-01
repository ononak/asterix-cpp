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

TEST(I034041Test, EncodesAndRoundTripsAntennaRotationPeriods) {
    struct TestCase {
        double period_seconds;
        std::array<std::byte, 2> bytes;
    };
    const std::array cases{
        TestCase{0.0, {std::byte{0x00}, std::byte{0x00}}},
        TestCase{0.0078125, {std::byte{0x00}, std::byte{0x01}}},
        TestCase{36.40625, {std::byte{0x12}, std::byte{0x34}}},
        TestCase{511.9921875, {std::byte{0xFF}, std::byte{0xFF}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.period_seconds);
        std::vector output{std::byte{0xAA}};
        writeI034_041(test_case.period_seconds, output);
        const std::vector expected{std::byte{0xAA}, test_case.bytes[0], test_case.bytes[1]};
        ASSERT_EQ(output, expected);

        core::BufferReader reader{std::span{output}.subspan(1)};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_041(reader, record));
        ASSERT_TRUE(record.antenna_rotation_period);
        EXPECT_DOUBLE_EQ(*record.antenna_rotation_period, test_case.period_seconds);
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034041Test, ReturnsFalseAndPreservesRecordForTruncatedInput) {
    const std::array bytes{std::byte{0x12}};
    for (std::size_t length = 0; length <= bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        record.antenna_rotation_period = 4.0;

        EXPECT_FALSE(readI034_041(reader, record));
        EXPECT_EQ(reader.offset(), 0U);
        ASSERT_TRUE(record.antenna_rotation_period);
        EXPECT_DOUBLE_EQ(*record.antenna_rotation_period, 4.0);
    }
}

} // namespace asterix::data_items
