#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace asterix::core {

TEST(AsterixStreamReaderTest, ReadsUnsignedBigEndianValueAndAdvances) {
    const std::array bytes{std::byte{0x12}, std::byte{0x34}, std::byte{0x56}, std::byte{0x78}};
    AsterixStreamReader reader{bytes};

    EXPECT_EQ(reader.readUnsignedBE(2), 0x1234u);
    EXPECT_EQ(reader.offset(), 2u);
    EXPECT_EQ(reader.remaining(), 2u);
    EXPECT_EQ(reader.readUnsignedBE(2), 0x5678u);
}

TEST(AsterixStreamReaderTest, ReadsFourByteUnsignedValue) {
    const std::array bytes{std::byte{0x12}, std::byte{0x34}, std::byte{0x56}, std::byte{0x78}};
    AsterixStreamReader reader{bytes};

    EXPECT_EQ(reader.readUnsignedBE(4), 0x12345678u);
}

TEST(AsterixStreamReaderTest, ReadsBytesAndAdvances) {
    const std::array bytes{std::byte{0x12}, std::byte{0x34}};
    AsterixStreamReader reader{bytes};

    const auto result = reader.readBytes(2);

    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(std::to_integer<std::uint8_t>(result[0]), 0x12u);
    EXPECT_EQ(std::to_integer<std::uint8_t>(result[1]), 0x34u);
    EXPECT_EQ(reader.offset(), 2u);
}

TEST(AsterixStreamReaderTest, ReadsSignedBigEndianValue) {
    const std::array bytes{std::byte{0xFF}, std::byte{0xFE}};
    AsterixStreamReader reader{bytes};

    EXPECT_EQ(reader.readSignedBE(2), -2);
}

TEST(AsterixStreamReaderTest, ReadsSignedFourByteValue) {
    const std::array bytes{std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFE}};
    AsterixStreamReader reader{bytes};

    EXPECT_EQ(reader.readSignedBE(4), -2);
}

TEST(AsterixStreamReaderTest, RejectsUnsupportedByteCounts) {
    const std::array bytes{std::byte{0x12}};
    AsterixStreamReader reader{bytes};

    EXPECT_THROW((void)reader.readUnsignedBE(0), std::invalid_argument);
    EXPECT_THROW((void)reader.readSignedBE(5), std::invalid_argument);
}

TEST(AsterixStreamReaderTest, RejectsReadsPastEndWithoutAdvancing) {
    const std::array bytes{std::byte{0x12}};
    AsterixStreamReader reader{bytes};

    EXPECT_THROW((void)reader.readUnsignedBE(2), std::out_of_range);
    EXPECT_THROW((void)reader.readBytes(2), std::out_of_range);
    EXPECT_EQ(reader.offset(), 0u);
}

} // namespace asterix::core
