#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace asterix::data_items {

TEST(I034060Test, DecodesAndRoundTripsAllSubfields) {
    const std::array bytes{std::byte{0x9C}, std::byte{0x5C}, std::byte{0xBC}, std::byte{0x40},
                           std::byte{0xF0}};
    core::BufferReader reader{bytes};
    cat034::Cat034ServiceMessageRecord record;

    ASSERT_TRUE(readI034_060(reader, record));
    ASSERT_TRUE(record.system_processing_mode);
    const auto &mode = *record.system_processing_mode;
    ASSERT_TRUE(mode.com);
    EXPECT_EQ(mode.com->red_rdp, cat034::ReductionStep::Step5);
    EXPECT_EQ(mode.com->red_xmt, cat034::ReductionStep::Step6);
    ASSERT_TRUE(mode.psr);
    EXPECT_TRUE(mode.psr->pol);
    EXPECT_EQ(mode.psr->red_rad, cat034::ReductionStep::Step3);
    EXPECT_EQ(mode.psr->stc, cat034::StcMap::Map4);
    ASSERT_TRUE(mode.ssr);
    EXPECT_EQ(mode.ssr->red_rad, cat034::ReductionStep::Step2);
    ASSERT_TRUE(mode.mds);
    EXPECT_EQ(mode.mds->red_rad, cat034::ReductionStep::Step7);
    EXPECT_TRUE(mode.mds->clu);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector output{std::byte{0xAA}};
    writeI034_060(mode, output);
    const std::vector expected{std::byte{0xAA}, std::byte{0x9C}, std::byte{0x5C},
                               std::byte{0xBC}, std::byte{0x40}, std::byte{0xF0}};
    EXPECT_EQ(output, expected);
}

TEST(I034060Test, EncodesAndDecodesSubfieldPresenceCombinations) {
    for (std::uint8_t combination = 0; combination < 16; ++combination) {
        SCOPED_TRACE(combination);
        cat034::SystemProcessingMode mode;
        std::uint8_t primary = 0;
        if (combination & 1) {
            mode.com.emplace();
            primary |= 0x80;
        }
        if (combination & 2) {
            mode.psr.emplace();
            primary |= 0x10;
        }
        if (combination & 4) {
            mode.ssr.emplace();
            primary |= 0x08;
        }
        if (combination & 8) {
            mode.mds.emplace();
            primary |= 0x04;
        }

        std::vector<std::byte> output;
        writeI034_060(mode, output);
        std::vector expected{static_cast<std::byte>(primary)};
        for (const bool present : std::array{mode.com.has_value(), mode.psr.has_value(),
                                             mode.ssr.has_value(), mode.mds.has_value()}) {
            if (present) {
                expected.push_back(std::byte{0x00});
            }
        }
        ASSERT_EQ(output, expected);

        core::BufferReader reader{output};
        cat034::Cat034ServiceMessageRecord record;
        record.system_processing_mode.emplace();
        record.system_processing_mode->com.emplace();
        record.system_processing_mode->psr.emplace();
        record.system_processing_mode->ssr.emplace();
        record.system_processing_mode->mds.emplace();
        ASSERT_TRUE(readI034_060(reader, record));
        ASSERT_TRUE(record.system_processing_mode);
        EXPECT_EQ(record.system_processing_mode->com.has_value(), mode.com.has_value());
        EXPECT_EQ(record.system_processing_mode->psr.has_value(), mode.psr.has_value());
        EXPECT_EQ(record.system_processing_mode->ssr.has_value(), mode.ssr.has_value());
        EXPECT_EQ(record.system_processing_mode->mds.has_value(), mode.mds.has_value());
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034060Test, EncodesAndDecodesStcMaps) {
    struct TestCase {
        cat034::StcMap stc;
        std::byte byte;
    };
    const std::array cases{
        TestCase{cat034::StcMap::Map1, std::byte{0x00}},
        TestCase{cat034::StcMap::Map2, std::byte{0x04}},
        TestCase{cat034::StcMap::Map3, std::byte{0x08}},
        TestCase{cat034::StcMap::Map4, std::byte{0x0C}},
    };
    for (const auto &test_case : cases) {
        SCOPED_TRACE(static_cast<int>(test_case.stc));
        cat034::SystemProcessingMode mode;
        mode.psr.emplace().stc = test_case.stc;

        std::vector<std::byte> output;
        writeI034_060(mode, output);
        ASSERT_EQ(output, (std::vector{std::byte{0x10}, test_case.byte}));

        core::BufferReader reader{output};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_060(reader, record));
        ASSERT_TRUE(record.system_processing_mode);
        ASSERT_TRUE(record.system_processing_mode->psr);
        EXPECT_EQ(record.system_processing_mode->psr->stc, test_case.stc);
    }
}

TEST(I034060Test, ReturnsFalseForTruncatedInput) {
    const std::array bytes{std::byte{0x9C}, std::byte{0x5C}, std::byte{0xBC}, std::byte{0x40},
                           std::byte{0xF0}};
    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        EXPECT_FALSE(readI034_060(reader, record));
    }
}

} // namespace asterix::data_items
