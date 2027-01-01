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

TEST(I034070Test, EncodesAndRoundTripsMessageCountValues) {
    const std::vector<cat034::MessageCountValue> values{
        {cat034::MessageCounterType::NoDetection, 0x0000},
        {cat034::MessageCounterType::SinglePsrTargetReports, 0x07FF},
        {cat034::MessageCounterType::ModeSFruitPerSector, 0x0123},
    };

    std::vector<std::byte> output;
    writeI034_070(values, output);
    const std::vector expected{
        std::byte{0x03}, std::byte{0x00}, std::byte{0x00}, std::byte{0x0F},
        std::byte{0xFF}, std::byte{0xA1}, std::byte{0x23},
    };
    EXPECT_EQ(output, expected);

    core::BufferReader reader{output};
    cat034::Cat034ServiceMessageRecord record;
    ASSERT_TRUE(readI034_070(reader, record));
    ASSERT_TRUE(record.message_count_values);
    ASSERT_EQ(record.message_count_values->size(), values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        EXPECT_EQ((*record.message_count_values)[i].type, values[i].type);
        EXPECT_EQ((*record.message_count_values)[i].count, values[i].count);
    }
    EXPECT_EQ(reader.remaining(), 0U);
}

TEST(I034070Test, RejectsUnsupportedAndTruncatedInput) {
    const std::array unsupported{
        std::byte{0x01},
        std::byte{0xA8},
        std::byte{0x00},
    };
    core::BufferReader unsupported_reader{unsupported};
    cat034::Cat034ServiceMessageRecord unsupported_record;
    EXPECT_FALSE(readI034_070(unsupported_reader, unsupported_record));
    EXPECT_FALSE(unsupported_record.message_count_values);

    for (std::size_t length = 0; length < 3; ++length) {
        core::BufferReader reader{std::span{unsupported}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        EXPECT_FALSE(readI034_070(reader, record));
        EXPECT_FALSE(record.message_count_values);
    }
}

TEST(I034070Test, FitsCounterIntoTheWireFormat) {
    std::vector<std::byte> output;
    writeI034_070({{cat034::MessageCounterType::ModeSFruitPerSector, 0x0800}}, output);
    EXPECT_EQ(output, (std::vector{std::byte{0x01}, std::byte{0xA0}, std::byte{0x00}}));
}

TEST(I034070Test, CapsRepetitionCountAt255) {
    std::vector<cat034::MessageCountValue> values(
        256, {cat034::MessageCounterType::NoDetection, 0x0001});
    std::vector<std::byte> output;
    writeI034_070(values, output);
    EXPECT_EQ(output.front(), std::byte{0xFF});
    EXPECT_EQ(output.size(), 1U + 255U * 2U);
}

} // namespace asterix::data_items
