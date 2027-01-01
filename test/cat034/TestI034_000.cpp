#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::data_items {

TEST(I034000Test, EncodesAndRoundTripsMessageTypes) {
    struct TestCase {
        cat034::MessageType type;
        std::byte byte;
    };
    const std::array cases{
        TestCase{cat034::MessageType::NorthMarker, std::byte{0x01}},
        TestCase{cat034::MessageType::SectorCrossing, std::byte{0x02}},
        TestCase{cat034::MessageType::GeographicalFiltering, std::byte{0x03}},
        TestCase{cat034::MessageType::JammingStrobe, std::byte{0x04}},
        TestCase{cat034::MessageType::SolarStorm, std::byte{0x05}},
        TestCase{cat034::MessageType::SsrJammingStrobe, std::byte{0x06}},
        TestCase{cat034::MessageType::ModeSJammingStrobe, std::byte{0x07}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(static_cast<int>(test_case.type));
        std::vector output{std::byte{0xAA}};
        writeI034_000(test_case.type, output);
        const std::vector expected{std::byte{0xAA}, test_case.byte};
        ASSERT_EQ(output, expected);

        const std::array bytes{test_case.byte};
        core::BufferReader reader{bytes};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_000(reader, record));
        EXPECT_EQ(record.message_type, test_case.type);
        EXPECT_EQ(reader.remaining(), 0U);

        std::vector<std::byte> reencoded;
        writeI034_000(record.message_type, reencoded);
        EXPECT_EQ(reencoded, (std::vector{test_case.byte}));
    }
}

TEST(I034000Test, ReturnsFalseForTruncatedInput) {
    const std::array<std::byte, 0> bytes{};
    core::BufferReader reader{bytes};
    cat034::Cat034ServiceMessageRecord record;
    record.message_type = cat034::MessageType::SectorCrossing;

    EXPECT_FALSE(readI034_000(reader, record));
    EXPECT_EQ(reader.offset(), 0U);
    EXPECT_EQ(record.message_type, cat034::MessageType::SectorCrossing);
}

} // namespace asterix::data_items
