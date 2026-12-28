#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace asterix::decoder {

TEST(I048161Test, EncodesAndRoundTripsTrackNumbers) {
    struct TestCase {
        std::uint16_t number;
        std::vector<std::byte> bytes;
    };
    const std::array cases{
        TestCase{0x000, {std::byte{0x00}, std::byte{0x00}}},
        TestCase{0xABC, {std::byte{0x0A}, std::byte{0xBC}}},
        TestCase{0xFFF, {std::byte{0x0F}, std::byte{0xFF}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(test_case.number);
        const cat048::TrackNumber original{.number = test_case.number};
        std::vector<std::byte> output;
        encodeI048_161(original, output);
        EXPECT_EQ(output, test_case.bytes);

        core::AsterixStreamReader reader{test_case.bytes};
        cat048::Cat048Record record;
        ASSERT_TRUE(decodeI048_161(reader, record));
        ASSERT_TRUE(record.track_number);
        EXPECT_EQ(record.track_number->number, original.number);
        EXPECT_EQ(reader.remaining(), 0U);

        std::vector<std::byte> reencoded;
        encodeI048_161(*record.track_number, reencoded);
        EXPECT_EQ(reencoded, test_case.bytes);
    }
}

TEST(I048161Test, ReturnsFalseAndLeavesRecordUnchangedWhenInputIsTruncated) {
    const std::array bytes{std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;
    record.track_number = cat048::TrackNumber{.number = 42};

    EXPECT_FALSE(decodeI048_161(reader, record));
    ASSERT_TRUE(record.track_number);
    EXPECT_EQ(record.track_number->number, 42);
    EXPECT_EQ(reader.offset(), 0U);
}

TEST(I048161Test, EncodingKeepsSpareBitsClear) {
    const cat048::TrackNumber track_number{.number = 0xFABC};
    std::vector<std::byte> output;

    encodeI048_161(track_number, output);

    const std::vector expected{std::byte{0x0A}, std::byte{0xBC}};
    EXPECT_EQ(output, expected);
}

} // namespace asterix::decoder
