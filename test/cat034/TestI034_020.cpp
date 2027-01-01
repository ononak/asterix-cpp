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

TEST(I034020Test, EncodesAndRoundTripsSectorNumbers) {
    struct TestCase {
        double azimuth_degrees;
        std::byte byte;
    };
    const std::array cases{
        TestCase{0.0, std::byte{0x00}},
        TestCase{1.40625, std::byte{0x01}},
        TestCase{90.0, std::byte{0x40}},
        TestCase{358.59375, std::byte{0xFF}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.azimuth_degrees);
        std::vector output{std::byte{0xAA}};
        writeI034_020(cat034::SectorNumber{test_case.azimuth_degrees}, output);
        ASSERT_EQ(output, (std::vector{std::byte{0xAA}, test_case.byte}));

        core::BufferReader reader{std::span{output}.subspan(1)};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_020(reader, record));
        ASSERT_TRUE(record.sector_number.has_value());
        EXPECT_DOUBLE_EQ(*record.sector_number, test_case.azimuth_degrees);
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034020Test, ReturnsFalseForTruncatedInput) {
    const std::array<std::byte, 0> bytes{};
    core::BufferReader reader{bytes};
    cat034::Cat034ServiceMessageRecord record;
    record.sector_number = cat034::SectorNumber{90.0};

    EXPECT_FALSE(readI034_020(reader, record));
    EXPECT_EQ(reader.offset(), 0U);
    ASSERT_TRUE(record.sector_number.has_value());
    EXPECT_DOUBLE_EQ(*record.sector_number, 90.0);
}

} // namespace asterix::data_items
