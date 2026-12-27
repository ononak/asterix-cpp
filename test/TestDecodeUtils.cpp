#include "core/Utils.h"
#include "utils/DecodeUtils.h"
#include "utils/IcaoCharacters.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <span>
#include <stdexcept>

namespace asterix::utils {

TEST(UnpackFieldTest, ExtractsShiftedField) {
    EXPECT_EQ(unpackField(0b10110100, 0b00111000), 0b110);
}

TEST(UnpackFieldTest, ExtractsLeastSignificantField) {
    EXPECT_EQ(unpackField(0b10100101, 0b00000111), 0b101);
}

TEST(UnpackFieldTest, ReturnsZeroWhenMaskedBitsAreClear) {
    EXPECT_EQ(unpackField(0b10100001, 0b00011100), 0);
}

TEST(UnpackFieldTest, ExtractsMostSignificantBit) {
    EXPECT_EQ(unpackField(0b10000000, 0b10000000), 1);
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

using TestField = DataItemGetter<TestRecord, std::uint8_t>;

constexpr std::uint8_t getHigh(const TestRecord &record) { return record.high; }
constexpr std::uint8_t getLow(const TestRecord &record) { return record.low; }

TEST(GetCategoryFieldTest, PacksFieldsAndSkipsNullGetters) {
    constexpr TestField fields[] = {{0xE0, getHigh}, {0x06, getLow}, {0, nullptr}};
    EXPECT_EQ(getCategoryField<std::uint8_t>(std::span<const TestField>{fields}, TestRecord{5, 2}),
              0xA4);
}

TEST(GetCategoryFieldTest, TruncatesValuesToFitMask) {
    constexpr TestField fields[] = {{0x06, getHigh}};
    constexpr TestField full_width[] = {{0xFF, getHigh}};
    EXPECT_EQ(getCategoryField<std::uint8_t>(std::span<const TestField>{fields}, TestRecord{3, 0}),
              0x06);
    EXPECT_EQ(
        getCategoryField<std::uint8_t>(std::span<const TestField>{full_width}, TestRecord{0xFF, 0}),
        0xFF);
    EXPECT_EQ(getCategoryField<std::uint8_t>(std::span<const TestField>{fields}, TestRecord{7, 0}),
              0x06);
}

TEST(GetCategoryFieldTest, RejectsZeroAndOverlappingMasks) {
    constexpr TestField zero_mask[] = {{0, getHigh}};
    constexpr TestField overlapping_masks[] = {{0x06, getHigh}, {0x0C, getLow}};
    EXPECT_THROW((void)getCategoryField<std::uint8_t>(std::span<const TestField>{zero_mask},
                                                      TestRecord{0, 0}),
                 std::invalid_argument);
    EXPECT_THROW((void)getCategoryField<std::uint8_t>(std::span<const TestField>{overlapping_masks},
                                                      TestRecord{0, 0}),
                 std::invalid_argument);
}

} // namespace
} // namespace asterix
