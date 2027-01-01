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

TEST(I034050Test, DecodesAndRoundTripsAllSubfields) {
    const std::array bytes{std::byte{0x9C}, std::byte{0xAA}, std::byte{0xD8},
                           std::byte{0x30}, std::byte{0xCD}, std::byte{0x80}};
    core::BufferReader reader{bytes};
    cat034::Cat034ServiceMessageRecord record;

    ASSERT_TRUE(readI034_050(reader, record));
    ASSERT_TRUE(record.system_configuration_and_status);
    const auto &status = *record.system_configuration_and_status;
    ASSERT_TRUE(status.com);
    EXPECT_TRUE(status.com->nogo);
    EXPECT_FALSE(status.com->rdpc);
    EXPECT_TRUE(status.com->rdpr);
    EXPECT_FALSE(status.com->ovl_rdp);
    EXPECT_TRUE(status.com->ovl_xmt);
    EXPECT_FALSE(status.com->msc);
    EXPECT_TRUE(status.com->tsv);

    ASSERT_TRUE(status.psr);
    EXPECT_TRUE(status.psr->ant);
    EXPECT_EQ(status.psr->ch_a_b, cat034::PsrChannelSelection::ChannelB);
    EXPECT_TRUE(status.psr->ovl);
    EXPECT_TRUE(status.psr->msc);

    ASSERT_TRUE(status.ssr);
    EXPECT_FALSE(status.ssr->ant);
    EXPECT_EQ(status.ssr->ch_a_b, cat034::SsrModeSChannelSelection::ChannelA);
    EXPECT_TRUE(status.ssr->ovl);
    EXPECT_FALSE(status.ssr->msc);

    ASSERT_TRUE(status.mds);
    EXPECT_TRUE(status.mds->ant);
    EXPECT_EQ(status.mds->ch_a_b, cat034::SsrModeSChannelSelection::ChannelB);
    EXPECT_FALSE(status.mds->ovl_sur);
    EXPECT_TRUE(status.mds->msc);
    EXPECT_TRUE(status.mds->scf);
    EXPECT_FALSE(status.mds->dlf);
    EXPECT_TRUE(status.mds->ovl_scf);
    EXPECT_TRUE(status.mds->ovl_dlf);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector output{std::byte{0xAA}};
    writeI034_050(status, output);
    const std::vector expected{std::byte{0xAA}, std::byte{0x9C}, std::byte{0xAA}, std::byte{0xD8},
                               std::byte{0x30}, std::byte{0xCD}, std::byte{0x80}};
    EXPECT_EQ(output, expected);
}

TEST(I034050Test, EncodesAndDecodesSubfieldPresenceCombinations) {
    for (std::uint8_t combination = 0; combination < 16; ++combination) {
        SCOPED_TRACE(combination);
        cat034::SystemConfigurationAndStatus status;
        std::uint8_t primary = 0;
        if (combination & 1) {
            status.com.emplace();
            primary |= 0x80;
        }
        if (combination & 2) {
            status.psr.emplace();
            primary |= 0x10;
        }
        if (combination & 4) {
            status.ssr.emplace();
            primary |= 0x08;
        }
        if (combination & 8) {
            status.mds.emplace();
            primary |= 0x04;
        }

        std::vector<std::byte> output;
        writeI034_050(status, output);
        std::vector expected{static_cast<std::byte>(primary)};
        if (status.com) {
            expected.push_back(std::byte{0x00});
        }
        if (status.psr) {
            expected.push_back(std::byte{0x00});
        }
        if (status.ssr) {
            expected.push_back(std::byte{0x00});
        }
        if (status.mds) {
            expected.push_back(std::byte{0x00});
            expected.push_back(std::byte{0x00});
        }
        ASSERT_EQ(output, expected);

        core::BufferReader reader{output};
        cat034::Cat034ServiceMessageRecord record;
        record.system_configuration_and_status.emplace();
        record.system_configuration_and_status->com.emplace();
        record.system_configuration_and_status->psr.emplace();
        record.system_configuration_and_status->ssr.emplace();
        record.system_configuration_and_status->mds.emplace();
        ASSERT_TRUE(readI034_050(reader, record));
        ASSERT_TRUE(record.system_configuration_and_status);
        EXPECT_EQ(record.system_configuration_and_status->com.has_value(), status.com.has_value());
        EXPECT_EQ(record.system_configuration_and_status->psr.has_value(), status.psr.has_value());
        EXPECT_EQ(record.system_configuration_and_status->ssr.has_value(), status.ssr.has_value());
        EXPECT_EQ(record.system_configuration_and_status->mds.has_value(), status.mds.has_value());
        EXPECT_EQ(reader.remaining(), 0U);
    }
}

TEST(I034050Test, EncodesAndDecodesChannelSelections) {
    struct TestCase {
        cat034::PsrChannelSelection psr;
        cat034::SsrModeSChannelSelection ssr;
        cat034::SsrModeSChannelSelection mds;
        std::array<std::byte, 4> bytes;
    };
    const std::array cases{
        TestCase{cat034::PsrChannelSelection::None,
                 cat034::SsrModeSChannelSelection::None,
                 cat034::SsrModeSChannelSelection::None,
                 {std::byte{0x00}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
        TestCase{cat034::PsrChannelSelection::ChannelA,
                 cat034::SsrModeSChannelSelection::ChannelB,
                 cat034::SsrModeSChannelSelection::ChannelA,
                 {std::byte{0x20}, std::byte{0x40}, std::byte{0x20}, std::byte{0x00}}},
        TestCase{cat034::PsrChannelSelection::ChannelB,
                 cat034::SsrModeSChannelSelection::ChannelA,
                 cat034::SsrModeSChannelSelection::ChannelB,
                 {std::byte{0x40}, std::byte{0x20}, std::byte{0x40}, std::byte{0x00}}},
        TestCase{cat034::PsrChannelSelection::Diversity,
                 cat034::SsrModeSChannelSelection::None,
                 cat034::SsrModeSChannelSelection::None,
                 {std::byte{0x60}, std::byte{0x00}, std::byte{0x00}, std::byte{0x00}}},
    };

    for (const auto &test_case : cases) {
        SCOPED_TRACE(static_cast<int>(test_case.psr));
        cat034::SystemConfigurationAndStatus status;
        status.psr.emplace().ch_a_b = test_case.psr;
        status.ssr.emplace().ch_a_b = test_case.ssr;
        status.mds.emplace().ch_a_b = test_case.mds;

        std::vector<std::byte> output;
        writeI034_050(status, output);
        const std::vector expected{std::byte{0x1C}, test_case.bytes[0], test_case.bytes[1],
                                   test_case.bytes[2], test_case.bytes[3]};
        ASSERT_EQ(output, expected);

        core::BufferReader reader{output};
        cat034::Cat034ServiceMessageRecord record;
        ASSERT_TRUE(readI034_050(reader, record));
        ASSERT_TRUE(record.system_configuration_and_status);
        ASSERT_TRUE(record.system_configuration_and_status->psr);
        ASSERT_TRUE(record.system_configuration_and_status->ssr);
        ASSERT_TRUE(record.system_configuration_and_status->mds);
        EXPECT_EQ(record.system_configuration_and_status->psr->ch_a_b, test_case.psr);
        EXPECT_EQ(record.system_configuration_and_status->ssr->ch_a_b, test_case.ssr);
        EXPECT_EQ(record.system_configuration_and_status->mds->ch_a_b, test_case.mds);
    }
}

TEST(I034050Test, ReturnsFalseForTruncatedInput) {
    const std::array bytes{std::byte{0x9C}, std::byte{0xAA}, std::byte{0xD8},
                           std::byte{0x30}, std::byte{0xCD}, std::byte{0x80}};
    for (std::size_t length = 0; length < bytes.size(); ++length) {
        SCOPED_TRACE(length);
        core::BufferReader reader{std::span{bytes}.first(length)};
        cat034::Cat034ServiceMessageRecord record;
        EXPECT_FALSE(readI034_050(reader, record));
    }
}

} // namespace asterix::data_items
