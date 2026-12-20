#include "utils/DecodeUtils.h"

#include <gtest/gtest.h>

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

} // namespace asterix::utils
