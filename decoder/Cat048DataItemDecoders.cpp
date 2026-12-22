#include "decoder/Cat048DataItemDecoders.h"

#include "cat048/Cat48Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"
#include "decoder/CommonDataItemDecoders.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <stdexcept>

namespace asterix {
namespace decoder {

namespace {

constexpr std::uint8_t kFxMask = 0x01;

// I048/020 specific

constexpr std::uint8_t kI048020TypMask = 0xE0;
constexpr std::uint8_t kI048020SimMask = 0x10;
constexpr std::uint8_t kI048020RdpMask = 0x08;
constexpr std::uint8_t kI048020SpiMask = 0x04;
constexpr std::uint8_t kI048020RabMask = 0x02;

constexpr std::uint8_t kI048020Ext1TstMask = 0x80;
constexpr std::uint8_t kI048020Ext1ErrMask = 0x40;
constexpr std::uint8_t kI048020Ext1XppMask = 0x20;
constexpr std::uint8_t kI048020Ext1MeMask = 0x10;
constexpr std::uint8_t kI048020Ext1MiMask = 0x08;
constexpr std::uint8_t kI048020Ext1FoeFriMask = 0x06;

constexpr std::uint8_t kI048020Ext2AdsbMask = 0xC0;
constexpr std::uint8_t kI048020Ext2ScnMask = 0x30;
constexpr std::uint8_t kI048020Ext2PaiMask = 0x0C;

constexpr std::uint8_t kI048020Ext3AcasxvMask = 0xF8;
constexpr std::uint8_t kI048020Ext3PoxprMask = 0x06;

constexpr std::uint8_t kI048020Ext4PoactMask = 0xC0;
constexpr std::uint8_t kI048020Ext4DtfxprMask = 0x30;
constexpr std::uint8_t kI048020Ext4DtfactMask = 0x0C;

constexpr std::uint8_t kI048020Ext5IrmxprMask = 0xC0;
constexpr std::uint8_t kI048020Ext5IrmactMask = 0x30;

constexpr std::uint8_t kI048020EpMask = 0x02;
constexpr std::uint8_t kI048020ValMask = 0x01;
constexpr std::uint8_t kI048020Ext3AcasxvEpMask = 0x10;
constexpr std::uint8_t kI048020Ext3AcasxvValMask = 0x0F;

constexpr DataItemField<cat048::TargetReportDescriptor, std::uint8_t>
    kTargetReportDescriptorFields[] = {
        {.mask = kI048020TypMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.type = static_cast<decltype(descriptor.type)>(value);
             }},
        {.mask = kI048020SimMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.sim = static_cast<decltype(descriptor.sim)>(value);
             }},
        {.mask = kI048020RdpMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.rdp_chain = static_cast<decltype(descriptor.rdp_chain)>(value);
             }},
        {.mask = kI048020SpiMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.spi = static_cast<decltype(descriptor.spi)>(value);
             }},
        {.mask = kI048020RabMask,
         .setter = [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
             descriptor.rab = static_cast<decltype(descriptor.rab)>(value);
         }}};

constexpr DataItemField<cat048::TargetReportDescriptor, std::uint8_t>
    kTargetReportDescriptorFieldsExtension1[] = {
        {.mask = kI048020Ext1TstMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.extension_1->tst =
                     static_cast<decltype(descriptor.extension_1->tst)>(value);
             }},
        {.mask = kI048020Ext1ErrMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.extension_1->err =
                     static_cast<decltype(descriptor.extension_1->err)>(value);
             }},
        {.mask = kI048020Ext1XppMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.extension_1->xpp =
                     static_cast<decltype(descriptor.extension_1->xpp)>(value);
             }},
        {.mask = kI048020Ext1MeMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.extension_1->me =
                     static_cast<decltype(descriptor.extension_1->me)>(value);
             }},
        {.mask = kI048020Ext1MiMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 descriptor.extension_1->mi =
                     static_cast<decltype(descriptor.extension_1->mi)>(value);
             }},
        {.mask = kI048020Ext1FoeFriMask,
         .setter = [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
             descriptor.extension_1->foe_fri =
                 static_cast<decltype(descriptor.extension_1->foe_fri)>(value);
         }}};

constexpr DataItemField<cat048::TargetReportDescriptor, std::uint8_t>
    kTargetReportDescriptorFieldsExtension2[] = {
        {.mask = kI048020Ext2AdsbMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 if ((value & kI048020EpMask) != 0U) {
                     descriptor.extension_2->adsb_information_available =
                         (value & kI048020ValMask) != 0U;
                 }
             }},
        {.mask = kI048020Ext2ScnMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 if ((value & kI048020EpMask) != 0U) {
                     descriptor.extension_2->scn_information_available =
                         (value & kI048020ValMask) != 0U;
                 }
             }},
        {.mask = kI048020Ext2PaiMask,
         .setter = [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
             if ((value & kI048020EpMask) != 0U) {
                 descriptor.extension_2->pai_information_available =
                     (value & kI048020ValMask) != 0U;
             }
         }}};

constexpr DataItemField<cat048::TargetReportDescriptor, std::uint8_t>
    kTargetReportDescriptorFieldsExtension3[] = {
        {.mask = kI048020Ext3AcasxvMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 if ((value & kI048020Ext3AcasxvEpMask) != 0U) {
                     descriptor.extension_3->acas_extended_version_code =
                         value & kI048020Ext3AcasxvValMask;
                 }
             }},
        {.mask = kI048020Ext3PoxprMask,
         .setter = [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
             if ((value & kI048020EpMask) != 0U) {
                 descriptor.extension_3->po_transponder_capability_supported =
                     (value & kI048020ValMask) != 0U;
             }
         }}};

constexpr DataItemField<cat048::TargetReportDescriptor, std::uint8_t>
    kTargetReportDescriptorFieldsExtension4[] = {
        {.mask = kI048020Ext4PoactMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 if ((value & kI048020EpMask) != 0U) {
                     descriptor.extension_4->po_active_for_current_plot =
                         (value & kI048020ValMask) != 0U;
                 }
             }},
        {.mask = kI048020Ext4DtfxprMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 if ((value & kI048020EpMask) != 0U) {
                     descriptor.extension_4->basic_dataflash_supported =
                         (value & kI048020ValMask) != 0U;
                 }
             }},
        {.mask = kI048020Ext4DtfactMask,
         .setter = [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
             if ((value & kI048020EpMask) != 0U) {
                 descriptor.extension_4->basic_dataflash_active_for_current_plot =
                     (value & kI048020ValMask) != 0U;
             }
         }}};

constexpr DataItemField<cat048::TargetReportDescriptor, std::uint8_t>
    kTargetReportDescriptorFieldsExtension5[] = {
        {.mask = kI048020Ext5IrmxprMask,
         .setter =
             [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
                 if ((value & kI048020EpMask) != 0U) {
                     descriptor.extension_5->irm_transponder_capable =
                         (value & kI048020ValMask) != 0U;
                 }
             }},
        {.mask = kI048020Ext5IrmactMask,
         .setter = [](cat048::TargetReportDescriptor &descriptor, std::uint8_t value) {
             if ((value & kI048020EpMask) != 0U) {
                 descriptor.extension_5->irm_active_for_current_plot =
                     (value & kI048020ValMask) != 0U;
             }
         }}};

cat048::TargetReportDescriptor decodeTargetReportDescriptor(core::AsterixStreamReader &reader) {
    using TargetReportDescriptorField = DataItemField<cat048::TargetReportDescriptor, std::uint8_t>;
    constexpr std::array<std::span<const TargetReportDescriptorField>, 6> fields = {
        kTargetReportDescriptorFields,           kTargetReportDescriptorFieldsExtension1,
        kTargetReportDescriptorFieldsExtension2, kTargetReportDescriptorFieldsExtension3,
        kTargetReportDescriptorFieldsExtension4, kTargetReportDescriptorFieldsExtension5};

    cat048::TargetReportDescriptor descriptor;
    std::size_t octet_position = 0;
    while (true) {
        const auto octet = static_cast<std::uint8_t>(reader.readUnsignedBE(1));

        switch (octet_position) {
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

        setCategoryField(fields[octet_position], descriptor, octet);

        if ((octet & kFxMask) == 0) {
            break;
        }
        if (octet_position + 1 == fields.size()) {
            throw std::invalid_argument("Unsupported target report descriptor extension");
        }
        ++octet_position;
    }
    return descriptor;
}
} // namespace

// I048/010 specific decoder
bool decodeI048_010(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {
    try {
        record.dsi = decodeDataSourceIdentifier(reader);
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

// I048/020 specific decoder

bool decodeI048_020(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {

    try {
        const auto decoded_data = decodeTargetReportDescriptor(reader);
        record.target_report_descriptor = decoded_data;
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    } catch (const std::invalid_argument &error) {
        std::cerr << error.what() << '\n';
        return false;
    }

    return true;
}

} // namespace decoder
} // namespace asterix
