#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "cat048/data_items/Cat048DataItems.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

TEST(Cat048DataItemDecodersTest, DecodesI048020AcrossAllExtensions) {
    const std::array bytes{std::byte{0xFF}, std::byte{0xFF}, std::byte{0xB5},
                           std::byte{0x97}, std::byte{0xBD}, std::byte{0xE0}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;

    ASSERT_TRUE(decodeI048_020(reader, record));

    const auto &descriptor = record.target_report_descriptor;
    EXPECT_EQ(descriptor.type, cat048::TargetReportType::ModeSRollCallAndPsr);
    EXPECT_EQ(descriptor.sim, cat048::Sim::SimulatedTarget);
    EXPECT_EQ(descriptor.rdp_chain, cat048::RdpChain::Chain2);
    EXPECT_EQ(descriptor.spi, cat048::Spi::Present);
    EXPECT_EQ(descriptor.rab, cat048::Rab::FixedTransponder);

    ASSERT_TRUE(descriptor.extension_1.has_value());
    EXPECT_TRUE(descriptor.extension_1->tst);
    EXPECT_TRUE(descriptor.extension_1->err);
    EXPECT_TRUE(descriptor.extension_1->xpp);
    EXPECT_TRUE(descriptor.extension_1->me);
    EXPECT_TRUE(descriptor.extension_1->mi);
    EXPECT_EQ(descriptor.extension_1->foe_fri, cat048::TargetReportFriendOrFoe::NoReply);

    ASSERT_TRUE(descriptor.extension_2.has_value());
    ASSERT_TRUE(descriptor.extension_2->adsb_information_available.has_value());
    EXPECT_FALSE(*descriptor.extension_2->adsb_information_available);
    ASSERT_TRUE(descriptor.extension_2->scn_information_available.has_value());
    EXPECT_TRUE(*descriptor.extension_2->scn_information_available);
    EXPECT_FALSE(descriptor.extension_2->pai_information_available.has_value());

    ASSERT_TRUE(descriptor.extension_3.has_value());
    ASSERT_TRUE(descriptor.extension_3->acas_extended_version_code.has_value());
    EXPECT_EQ(*descriptor.extension_3->acas_extended_version_code, 2U);
    ASSERT_TRUE(descriptor.extension_3->po_transponder_capability_supported.has_value());
    EXPECT_TRUE(*descriptor.extension_3->po_transponder_capability_supported);

    ASSERT_TRUE(descriptor.extension_4.has_value());
    ASSERT_TRUE(descriptor.extension_4->po_active_for_current_plot.has_value());
    EXPECT_FALSE(*descriptor.extension_4->po_active_for_current_plot);
    ASSERT_TRUE(descriptor.extension_4->basic_dataflash_supported.has_value());
    EXPECT_TRUE(*descriptor.extension_4->basic_dataflash_supported);
    ASSERT_TRUE(descriptor.extension_4->basic_dataflash_active_for_current_plot.has_value());
    EXPECT_TRUE(*descriptor.extension_4->basic_dataflash_active_for_current_plot);

    ASSERT_TRUE(descriptor.extension_5.has_value());
    ASSERT_TRUE(descriptor.extension_5->irm_transponder_capable.has_value());
    EXPECT_TRUE(*descriptor.extension_5->irm_transponder_capable);
    ASSERT_TRUE(descriptor.extension_5->irm_active_for_current_plot.has_value());
    EXPECT_FALSE(*descriptor.extension_5->irm_active_for_current_plot);
    EXPECT_EQ(reader.offset(), bytes.size());
}

TEST(Cat048DataItemDecodersTest, LeavesI048020DescriptorUnchangedWhenInputIsTruncated) {
    const std::array bytes{std::byte{0x01}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;
    auto &descriptor = record.target_report_descriptor;
    descriptor.type = cat048::TargetReportType::SingleSsrDetection;
    descriptor.sim = cat048::Sim::SimulatedTarget;
    descriptor.rdp_chain = cat048::RdpChain::Chain2;
    descriptor.spi = cat048::Spi::Present;
    descriptor.rab = cat048::Rab::FixedTransponder;
    descriptor.extension_1.emplace(true, false, true, false, true,
                                   cat048::TargetReportFriendOrFoe::FriendlyTarget);
    descriptor.extension_2.emplace(true, false, true);
    descriptor.extension_3.emplace(std::uint8_t{1}, true);
    descriptor.extension_4.emplace(true, false, true);
    descriptor.extension_5.emplace(true, false);

    EXPECT_FALSE(decodeI048_020(reader, record));

    EXPECT_EQ(descriptor.type, cat048::TargetReportType::SingleSsrDetection);
    EXPECT_EQ(descriptor.sim, cat048::Sim::SimulatedTarget);
    EXPECT_EQ(descriptor.rdp_chain, cat048::RdpChain::Chain2);
    EXPECT_EQ(descriptor.spi, cat048::Spi::Present);
    EXPECT_EQ(descriptor.rab, cat048::Rab::FixedTransponder);

    ASSERT_TRUE(descriptor.extension_1.has_value());
    EXPECT_TRUE(descriptor.extension_1->tst);
    EXPECT_FALSE(descriptor.extension_1->err);
    EXPECT_TRUE(descriptor.extension_1->xpp);
    EXPECT_FALSE(descriptor.extension_1->me);
    EXPECT_TRUE(descriptor.extension_1->mi);
    EXPECT_EQ(descriptor.extension_1->foe_fri, cat048::TargetReportFriendOrFoe::FriendlyTarget);

    ASSERT_TRUE(descriptor.extension_2.has_value());
    ASSERT_TRUE(descriptor.extension_2->adsb_information_available.has_value());
    EXPECT_TRUE(*descriptor.extension_2->adsb_information_available);
    ASSERT_TRUE(descriptor.extension_2->scn_information_available.has_value());
    EXPECT_FALSE(*descriptor.extension_2->scn_information_available);
    ASSERT_TRUE(descriptor.extension_2->pai_information_available.has_value());
    EXPECT_TRUE(*descriptor.extension_2->pai_information_available);

    ASSERT_TRUE(descriptor.extension_3.has_value());
    ASSERT_TRUE(descriptor.extension_3->acas_extended_version_code.has_value());
    EXPECT_EQ(*descriptor.extension_3->acas_extended_version_code, 1U);
    ASSERT_TRUE(descriptor.extension_3->po_transponder_capability_supported.has_value());
    EXPECT_TRUE(*descriptor.extension_3->po_transponder_capability_supported);

    ASSERT_TRUE(descriptor.extension_4.has_value());
    ASSERT_TRUE(descriptor.extension_4->po_active_for_current_plot.has_value());
    EXPECT_TRUE(*descriptor.extension_4->po_active_for_current_plot);
    ASSERT_TRUE(descriptor.extension_4->basic_dataflash_supported.has_value());
    EXPECT_FALSE(*descriptor.extension_4->basic_dataflash_supported);
    ASSERT_TRUE(descriptor.extension_4->basic_dataflash_active_for_current_plot.has_value());
    EXPECT_TRUE(*descriptor.extension_4->basic_dataflash_active_for_current_plot);

    ASSERT_TRUE(descriptor.extension_5.has_value());
    ASSERT_TRUE(descriptor.extension_5->irm_transponder_capable.has_value());
    EXPECT_TRUE(*descriptor.extension_5->irm_transponder_capable);
    ASSERT_TRUE(descriptor.extension_5->irm_active_for_current_plot.has_value());
    EXPECT_FALSE(*descriptor.extension_5->irm_active_for_current_plot);
}

TEST(Cat048DataItemDecodersTest, PreservesUnknownAcasVersionCode) {
    const std::array bytes{std::byte{0xFF}, std::byte{0xFF}, std::byte{0xB5}, std::byte{0x98}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;

    ASSERT_TRUE(decodeI048_020(reader, record));
    ASSERT_TRUE(record.target_report_descriptor.extension_3.has_value());
    ASSERT_TRUE(
        record.target_report_descriptor.extension_3->acas_extended_version_code.has_value());
    EXPECT_EQ(*record.target_report_descriptor.extension_3->acas_extended_version_code, 3U);
}

TEST(Cat048DataItemEncodersTest, RoundTripsPopulatedDescriptor) {
    cat048::TargetReportDescriptor descriptor;
    descriptor.type = cat048::TargetReportType::SingleSsrDetection;
    descriptor.sim = cat048::Sim::SimulatedTarget;
    descriptor.rdp_chain = cat048::RdpChain::Chain1;
    descriptor.spi = cat048::Spi::Present;
    descriptor.rab = cat048::Rab::TargetTransponder;
    descriptor.extension_1.emplace(true, false, true, false, true,
                                   cat048::TargetReportFriendOrFoe::FriendlyTarget);
    descriptor.extension_2.emplace(false, true, std::nullopt);
    descriptor.extension_3.emplace(std::uint8_t{2}, true);
    descriptor.extension_4.emplace(false, true, true);
    descriptor.extension_5.emplace(true, false);

    std::vector<std::byte> output{std::byte{0x42}};
    encodeI048_020(descriptor, output);
    const std::vector expected{std::byte{0x42}, std::byte{0x55}, std::byte{0xAB}, std::byte{0xB1},
                               std::byte{0x97}, std::byte{0xBD}, std::byte{0xE0}};
    ASSERT_EQ(output, expected);

    core::AsterixStreamReader reader{std::span{output}.subspan(1)};
    cat048::Cat48Record decoded;
    ASSERT_TRUE(decodeI048_020(reader, decoded));
    const auto &result = decoded.target_report_descriptor;
    EXPECT_EQ(result.type, descriptor.type);
    EXPECT_EQ(result.sim, descriptor.sim);
    EXPECT_EQ(result.rdp_chain, descriptor.rdp_chain);
    EXPECT_EQ(result.spi, descriptor.spi);
    EXPECT_EQ(result.rab, descriptor.rab);

    ASSERT_TRUE(result.extension_1);
    EXPECT_EQ(result.extension_1->tst, descriptor.extension_1->tst);
    EXPECT_EQ(result.extension_1->err, descriptor.extension_1->err);
    EXPECT_EQ(result.extension_1->xpp, descriptor.extension_1->xpp);
    EXPECT_EQ(result.extension_1->me, descriptor.extension_1->me);
    EXPECT_EQ(result.extension_1->mi, descriptor.extension_1->mi);
    EXPECT_EQ(result.extension_1->foe_fri, descriptor.extension_1->foe_fri);

    ASSERT_TRUE(result.extension_2);
    EXPECT_EQ(result.extension_2->adsb_information_available,
              descriptor.extension_2->adsb_information_available);
    EXPECT_EQ(result.extension_2->scn_information_available,
              descriptor.extension_2->scn_information_available);
    EXPECT_EQ(result.extension_2->pai_information_available,
              descriptor.extension_2->pai_information_available);

    ASSERT_TRUE(result.extension_3);
    EXPECT_EQ(result.extension_3->acas_extended_version_code,
              descriptor.extension_3->acas_extended_version_code);
    EXPECT_EQ(result.extension_3->po_transponder_capability_supported,
              descriptor.extension_3->po_transponder_capability_supported);

    ASSERT_TRUE(result.extension_4);
    EXPECT_EQ(result.extension_4->po_active_for_current_plot,
              descriptor.extension_4->po_active_for_current_plot);
    EXPECT_EQ(result.extension_4->basic_dataflash_supported,
              descriptor.extension_4->basic_dataflash_supported);
    EXPECT_EQ(result.extension_4->basic_dataflash_active_for_current_plot,
              descriptor.extension_4->basic_dataflash_active_for_current_plot);

    ASSERT_TRUE(result.extension_5);
    EXPECT_EQ(result.extension_5->irm_transponder_capable,
              descriptor.extension_5->irm_transponder_capable);
    EXPECT_EQ(result.extension_5->irm_active_for_current_plot,
              descriptor.extension_5->irm_active_for_current_plot);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded{std::byte{0x42}};
    encodeI048_020(result, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(Cat048DataItemEncodersTest, RoundTripsFxForEveryPossibleFinalExtension) {
    for (std::size_t last_extension = 0; last_extension <= 5; ++last_extension) {
        cat048::TargetReportDescriptor descriptor;
        switch (last_extension) {
        case 1:
            descriptor.extension_1.emplace();
            break;
        case 2:
            descriptor.extension_2.emplace();
            break;
        case 3:
            descriptor.extension_3.emplace();
            break;
        case 4:
            descriptor.extension_4.emplace();
            break;
        case 5:
            descriptor.extension_5.emplace();
            break;
        default:
            break;
        }

        std::vector<std::byte> output;
        encodeI048_020(descriptor, output);
        std::vector<std::byte> expected(last_extension + 1, std::byte{0x01});
        expected.back() = std::byte{0x00};
        ASSERT_EQ(output, expected) << "last extension: " << last_extension;

        core::AsterixStreamReader reader{output};
        cat048::Cat48Record decoded;
        ASSERT_TRUE(decodeI048_020(reader, decoded)) << "last extension: " << last_extension;
        const auto &result = decoded.target_report_descriptor;
        EXPECT_EQ(result.extension_1.has_value(), last_extension >= 1);
        EXPECT_EQ(result.extension_2.has_value(), last_extension >= 2);
        EXPECT_EQ(result.extension_3.has_value(), last_extension >= 3);
        EXPECT_EQ(result.extension_4.has_value(), last_extension >= 4);
        EXPECT_EQ(result.extension_5.has_value(), last_extension >= 5);
        if (result.extension_2) {
            EXPECT_FALSE(result.extension_2->adsb_information_available);
            EXPECT_FALSE(result.extension_2->scn_information_available);
            EXPECT_FALSE(result.extension_2->pai_information_available);
        }
        if (result.extension_3) {
            EXPECT_FALSE(result.extension_3->acas_extended_version_code);
            EXPECT_FALSE(result.extension_3->po_transponder_capability_supported);
        }
        if (result.extension_4) {
            EXPECT_FALSE(result.extension_4->po_active_for_current_plot);
            EXPECT_FALSE(result.extension_4->basic_dataflash_supported);
            EXPECT_FALSE(result.extension_4->basic_dataflash_active_for_current_plot);
        }
        if (result.extension_5) {
            EXPECT_FALSE(result.extension_5->irm_transponder_capable);
            EXPECT_FALSE(result.extension_5->irm_active_for_current_plot);
        }
        EXPECT_EQ(reader.remaining(), 0U);

        std::vector<std::byte> reencoded;
        encodeI048_020(result, reencoded);
        EXPECT_EQ(reencoded, output) << "last extension: " << last_extension;
    }
}

TEST(Cat048DataItemEncodersTest, RoundTripsEachField) {
    const std::array<std::vector<std::uint8_t>, 6> field_values{{
        {0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80},
        {0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80},
        {0x80, 0xC0, 0x20, 0x30, 0x08, 0x0C},
        {0x80, 0x88, 0x90, 0xA0, 0xC0, 0x04, 0x06},
        {0x80, 0xC0, 0x20, 0x30, 0x08, 0x0C},
        {0x80, 0xC0, 0x20, 0x30},
    }};

    for (std::size_t octet = 0; octet < field_values.size(); ++octet) {
        for (const auto value : field_values[octet]) {
            std::vector<std::byte> encoded(octet + 1, std::byte{0x01});
            encoded.back() = static_cast<std::byte>(value);
            core::AsterixStreamReader reader{encoded};
            cat048::Cat48Record decoded;
            ASSERT_TRUE(decodeI048_020(reader, decoded));

            std::vector<std::byte> output;
            encodeI048_020(decoded.target_report_descriptor, output);
            EXPECT_EQ(output, encoded) << "octet: " << octet << ", value: " << +value;
        }
    }
}

TEST(Cat048DataItemEncodersTest, PreservesUnknownAcasVersionCode) {
    cat048::TargetReportDescriptor descriptor;
    descriptor.extension_3.emplace(std::uint8_t{15}, std::nullopt);
    std::vector<std::byte> output;
    encodeI048_020(descriptor, output);
    const std::vector expected{std::byte{0x01}, std::byte{0x01}, std::byte{0x01}, std::byte{0xF8}};
    ASSERT_EQ(output, expected);

    core::AsterixStreamReader reader{output};
    cat048::Cat48Record decoded;
    ASSERT_TRUE(decodeI048_020(reader, decoded));
    ASSERT_TRUE(decoded.target_report_descriptor.extension_3);
    ASSERT_TRUE(decoded.target_report_descriptor.extension_3->acas_extended_version_code);
    EXPECT_EQ(*decoded.target_report_descriptor.extension_3->acas_extended_version_code, 15U);
}

TEST(Cat048DataItemEncodersTest, RejectsOutOfRangeValuesWithoutChangingOutput) {
    cat048::TargetReportDescriptor descriptor;
    std::vector<std::byte> output{std::byte{0x42}};
    const auto original = output;

    descriptor.type = static_cast<cat048::TargetReportType>(8);
    EXPECT_THROW(encodeI048_020(descriptor, output), std::out_of_range);
    EXPECT_EQ(output, original);

    descriptor.type = cat048::TargetReportType::NoDetection;
    descriptor.extension_1.emplace();
    descriptor.extension_1->foe_fri = static_cast<cat048::TargetReportFriendOrFoe>(4);
    EXPECT_THROW(encodeI048_020(descriptor, output), std::out_of_range);
    EXPECT_EQ(output, original);

    descriptor.extension_1->foe_fri = cat048::TargetReportFriendOrFoe::NoMode4Interrogation;
    descriptor.extension_3.emplace(std::uint8_t{16}, std::nullopt);
    EXPECT_THROW(encodeI048_020(descriptor, output), std::out_of_range);
    EXPECT_EQ(output, original);
}

} // namespace asterix::decoder
