#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

TEST(I048240Test, EncodesAndRoundTripsKnownIdentification) {
    const cat048::AircraftIdentification original{
        .identification = {'K', 'L', 'M', '1', '0', '2', '3', ' '}};
    const std::vector expected{std::byte{0x2C}, std::byte{0xC3}, std::byte{0x71},
                               std::byte{0xC3}, std::byte{0x2C}, std::byte{0xE0}};
    std::vector<std::byte> output;
    encodeI048_240(original, output);
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{expected};
    cat048::Cat048Record record;
    ASSERT_TRUE(decodeI048_240(reader, record));
    ASSERT_TRUE(record.aircraft_identification);
    EXPECT_EQ(record.aircraft_identification->identification, original.identification);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_240(*record.aircraft_identification, reencoded);
    EXPECT_EQ(reencoded, expected);
}

TEST(I048240Test, ReturnsFalseForTruncatedOrUnsupportedInput) {
    const std::array bytes{std::byte{0x2C}, std::byte{0xC3}, std::byte{0x71},
                           std::byte{0xC3}, std::byte{0x2C}, std::byte{0xE0}};
    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::AsterixStreamReader reader{std::span{bytes}.first(length)};
        cat048::Cat048Record record;
        EXPECT_FALSE(decodeI048_240(reader, record));
    }

    const std::array unsupported{std::byte{0x00}, std::byte{0x00}, std::byte{0x00},
                                 std::byte{0x00}, std::byte{0x00}, std::byte{0x00}};
    core::AsterixStreamReader reader{unsupported};
    cat048::Cat048Record record;
    EXPECT_FALSE(decodeI048_240(reader, record));
}

TEST(I048240Test, AppendsOutputAndRejectsUnsupportedCharacters) {
    const cat048::AircraftIdentification valid{
        .identification = {'K', 'L', 'M', '1', '0', '2', '3', ' '}};
    std::vector output{std::byte{0xAA}};
    encodeI048_240(valid, output);
    const std::vector expected{std::byte{0xAA}, std::byte{0x2C}, std::byte{0xC3}, std::byte{0x71},
                               std::byte{0xC3}, std::byte{0x2C}, std::byte{0xE0}};
    ASSERT_EQ(output, expected);

    auto invalid = valid;
    invalid.identification[7] = '!';
    EXPECT_THROW(encodeI048_240(invalid, output), std::invalid_argument);
    EXPECT_EQ(output, expected);
}

} // namespace asterix::decoder
