#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

TEST(I048240Test, EncodesAndRoundTripsKnownIdentification) {
    const cat048::AircraftIdentification original{'K', 'L', 'M', '1', '0', '2', '3', ' '};
    const std::vector expected{std::byte{0x2C}, std::byte{0xC3}, std::byte{0x71},
                               std::byte{0xC3}, std::byte{0x2C}, std::byte{0xE0}};
    std::vector<std::byte> output;
    writeI048_240(original, output);
    EXPECT_EQ(output, expected);

    core::BufferReader reader{expected};
    cat048::Cat048TargetReport record;
    ASSERT_TRUE(readI048_240(reader, record));
    ASSERT_TRUE(record.aircraft_identification);
    EXPECT_EQ(*record.aircraft_identification, original);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    writeI048_240(*record.aircraft_identification, reencoded);
    EXPECT_EQ(reencoded, expected);
}

TEST(I048240Test, ReturnsFalseForTruncatedOrUnsupportedInput) {
    const std::array bytes{std::byte{0x2C}, std::byte{0xC3}, std::byte{0x71},
                           std::byte{0xC3}, std::byte{0x2C}, std::byte{0xE0}};
    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat048::Cat048TargetReport record;
        EXPECT_FALSE(readI048_240(reader, record));
    }

    const std::array unsupported{std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
                                 std::byte{0x00}, std::byte{0x00}, std::byte{0x00}};
    core::BufferReader reader{unsupported};
    cat048::Cat048TargetReport record;
    EXPECT_FALSE(readI048_240(reader, record));
}

TEST(I048240Test, AppendsOutputAndRejectsUnsupportedCharacters) {
    const cat048::AircraftIdentification valid{'K', 'L', 'M', '1', '0', '2', '3', ' '};
    std::vector output{std::byte{0xAA}};
    writeI048_240(valid, output);
    const std::vector expected{std::byte{0xAA}, std::byte{0x2C}, std::byte{0xC3}, std::byte{0x71},
                               std::byte{0xC3}, std::byte{0x2C}, std::byte{0xE0}};
    ASSERT_EQ(output, expected);

    auto invalid = valid;
    invalid[7] = '!';
    EXPECT_THROW(writeI048_240(invalid, output), std::invalid_argument);
    EXPECT_EQ(output, expected);
}

} // namespace asterix::data_items
