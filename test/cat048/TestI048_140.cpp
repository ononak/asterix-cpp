#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat_common/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::data_items {

TEST(I048140Test, EncodesAndRoundTripsTimeOfDay) {
    const cat_common::TimeOfDay original{.seconds_since_midnight = 1.5};
    std::vector<std::byte> output;

    writeI048_140(original, output);
    const std::vector expected{std::byte{0x00}, std::byte{0x00}, std::byte{0xC0}};
    EXPECT_EQ(output, expected);

    core::BufferReader reader{output};
    cat048::Cat048TargetReport decoded;
    ASSERT_TRUE(readI048_140(reader, decoded));
    ASSERT_TRUE(decoded.time_of_day);
    EXPECT_DOUBLE_EQ(decoded.time_of_day->seconds_since_midnight, original.seconds_since_midnight);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    writeI048_140(*decoded.time_of_day, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(I048140Test, ReturnsFalseAndLeavesRecordUnchangedWhenInputIsTruncated) {
    const std::array bytes{std::byte{0x00}, std::byte{0x00}};
    core::BufferReader reader{bytes};
    cat048::Cat048TargetReport record;
    record.time_of_day = cat_common::TimeOfDay{.seconds_since_midnight = 42.0};

    EXPECT_FALSE(readI048_140(reader, record));
    ASSERT_TRUE(record.time_of_day);
    EXPECT_DOUBLE_EQ(record.time_of_day->seconds_since_midnight, 42.0);
    EXPECT_EQ(reader.offset(), 0U);
}

} // namespace asterix::data_items
