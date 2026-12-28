#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace asterix::decoder {

TEST(I048220Test, EncodesAndRoundTripsKnownAddresses) {
    struct TestCase {
        std::uint32_t address;
        std::vector<std::byte> bytes;
    };
    const std::array cases{
        TestCase{0x000000, {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{0x812345, {std::byte{0x81}, std::byte{0x23}, std::byte{0x45}}},
        TestCase{0xFFFFFF, {std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.address);
        const cat048::AircraftAddress original{.address = test_case.address};
        std::vector<std::byte> output;
        encodeI048_220(original, output);
        EXPECT_EQ(output, test_case.bytes);

        core::AsterixStreamReader reader{test_case.bytes};
        cat048::Cat048Record record;
        ASSERT_TRUE(decodeI048_220(reader, record));
        ASSERT_TRUE(record.aircraft_address);
        EXPECT_EQ(record.aircraft_address->address, original.address);
        EXPECT_EQ(reader.remaining(), 0U);

        std::vector<std::byte> reencoded;
        encodeI048_220(*record.aircraft_address, reencoded);
        EXPECT_EQ(reencoded, test_case.bytes);
    }
}

TEST(I048220Test, ReturnsFalseForTruncatedInput) {
    const std::array bytes{std::byte{0x81}, std::byte{0x23}, std::byte{0x45}};

    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::AsterixStreamReader reader{std::span{bytes}.first(length)};
        cat048::Cat048Record record;
        EXPECT_FALSE(decodeI048_220(reader, record));
    }
}

} // namespace asterix::decoder
