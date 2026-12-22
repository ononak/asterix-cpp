#include "cat048/Cat48Record.h"
#include "core/AsterixStreamReader.h"
#include "decoder/Cat048DataItemDecoders.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace asterix::decoder {

TEST(Cat048DataItemDecodersTest, DecodesI048010) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;

    EXPECT_TRUE(decodeI048_010(reader, record));

    EXPECT_EQ(record.dsi.sac, 0x05);
    EXPECT_EQ(record.dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

TEST(Cat048DataItemDecodersTest, LeavesRecordUnchangedWhenI048010InputIsTruncated) {
    const std::array bytes{std::byte{0x05}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat48Record record;
    record.dsi = {0xAA, 0xBB};

    EXPECT_FALSE(decodeI048_010(reader, record));

    EXPECT_EQ(record.dsi.sac, 0xAA);
    EXPECT_EQ(record.dsi.sic, 0xBB);
}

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

} // namespace asterix::decoder
