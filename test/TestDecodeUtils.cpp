#include "core/Utils.h"
#include "utils/IcaoCharacters.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace asterix::utils {

TEST(ExtractBitsTest, ExtractsShiftedField) {
    EXPECT_EQ(core::extractBits<std::uint8_t>(0b10110100, 0b00111000), 0b110);
}

TEST(ExtractBitsTest, ExtractsLeastSignificantField) {
    EXPECT_EQ(core::extractBits<std::uint8_t>(0b10100101, 0b00000111), 0b101);
}

TEST(ExtractBitsTest, ReturnsZeroWhenMaskedBitsAreClear) {
    EXPECT_EQ(core::extractBits<std::uint8_t>(0b10100001, 0b00011100), 0);
}

TEST(ExtractBitsTest, ExtractsMostSignificantBit) {
    EXPECT_EQ(core::extractBits<std::uint8_t>(0b10000000, 0b10000000), 1);
}

TEST(AsBytesTest, ConvertsFullWidthToBigEndianBytes) {
    const std::array one_byte{std::byte{0xAB}};
    const std::array two_bytes{std::byte{0x12}, std::byte{0x34}};
    const std::array four_bytes{std::byte{0x00}, std::byte{0x12}, std::byte{0x34}, std::byte{0x56}};
    const std::array eight_bytes{std::byte{0x01}, std::byte{0x23}, std::byte{0x45},
                                 std::byte{0x67}, std::byte{0x89}, std::byte{0xAB},
                                 std::byte{0xCD}, std::byte{0xEF}};

    EXPECT_EQ(core::asBytes(std::uint8_t{0xAB}), one_byte);
    EXPECT_EQ(core::asBytes(std::uint16_t{0x1234}), two_bytes);
    EXPECT_EQ(core::asBytes(std::uint32_t{0x00123456}), four_bytes);
    EXPECT_EQ(core::asBytes(std::uint64_t{0x0123456789ABCDEF}), eight_bytes);
}

TEST(IcaoCharactersTest, ConvertsSupportedCharactersAndRejectsUnsupportedValues) {
    EXPECT_EQ(decodeIcaoCharacter(1), 'A');
    EXPECT_EQ(decodeIcaoCharacter(26), 'Z');
    EXPECT_EQ(decodeIcaoCharacter(48), '0');
    EXPECT_EQ(decodeIcaoCharacter(57), '9');
    EXPECT_EQ(decodeIcaoCharacter(32), ' ');
    EXPECT_EQ(encodeIcaoCharacter('A'), 1);
    EXPECT_EQ(encodeIcaoCharacter('Z'), 26);
    EXPECT_EQ(encodeIcaoCharacter('0'), 48);
    EXPECT_EQ(encodeIcaoCharacter('9'), 57);
    EXPECT_EQ(encodeIcaoCharacter(' '), 32);
    EXPECT_THROW((void)decodeIcaoCharacter(0), std::invalid_argument);
    EXPECT_THROW((void)decodeIcaoCharacter(63), std::invalid_argument);
    EXPECT_THROW((void)encodeIcaoCharacter('a'), std::invalid_argument);
}

} // namespace asterix::utils

namespace asterix {
namespace {

struct TestRecord {
    std::uint8_t high;
    std::uint8_t low;
};

using TestField = core::DataItemGetter<TestRecord, std::uint8_t>;

constexpr std::uint8_t getHigh(const TestRecord &record) { return record.high; }
constexpr std::uint8_t getLow(const TestRecord &record) { return record.low; }

TEST(GetCategoryFieldTest, PacksFieldsAndSkipsNullGetters) {
    constexpr TestField fields[] = {{0xE0, getHigh}, {0x06, getLow}, {0, nullptr}};
    EXPECT_EQ(
        core::getCategoryField<std::uint8_t>(std::span<const TestField>{fields}, TestRecord{5, 2}),
        0xA4);
}

TEST(GetCategoryFieldTest, TruncatesValuesToFitMask) {
    constexpr TestField fields[] = {{0x06, getHigh}};
    constexpr TestField full_width[] = {{0xFF, getHigh}};
    EXPECT_EQ(
        core::getCategoryField<std::uint8_t>(std::span<const TestField>{fields}, TestRecord{3, 0}),
        0x06);
    EXPECT_EQ(core::getCategoryField<std::uint8_t>(std::span<const TestField>{full_width},
                                                   TestRecord{0xFF, 0}),
              0xFF);
    EXPECT_EQ(
        core::getCategoryField<std::uint8_t>(std::span<const TestField>{fields}, TestRecord{7, 0}),
        0x06);
}

TEST(GetCategoryFieldTest, RejectsZeroAndOverlappingMasks) {
    constexpr TestField zero_mask[] = {{0, getHigh}};
    constexpr TestField overlapping_masks[] = {{0x06, getHigh}, {0x0C, getLow}};
    EXPECT_THROW((void)core::getCategoryField<std::uint8_t>(std::span<const TestField>{zero_mask},
                                                            TestRecord{0, 0}),
                 std::invalid_argument);
    EXPECT_THROW((void)core::getCategoryField<std::uint8_t>(
                     std::span<const TestField>{overlapping_masks}, TestRecord{0, 0}),
                 std::invalid_argument);
}

} // namespace
} // namespace asterix
