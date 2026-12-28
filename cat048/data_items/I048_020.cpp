#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace asterix {
namespace decoder {

namespace {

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

constexpr core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>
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

constexpr core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>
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

constexpr core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>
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

constexpr core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>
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

constexpr core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>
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

constexpr core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>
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

std::uint8_t encodeOptionalBool(const std::optional<bool> &value) {
    if (!value.has_value()) {
        return 0;
    }
    return static_cast<std::uint8_t>(kI048020EpMask | (*value ? kI048020ValMask : 0U));
}

template <typename TRecord, std::size_t N>
std::uint8_t encodeFields(const core::DataItemGetter<TRecord, std::uint8_t> (&fields)[N],
                          const TRecord &record) {
    return core::getCategoryField<std::uint8_t>(
        std::span<const core::DataItemGetter<TRecord, std::uint8_t>>{fields}, record);
}

constexpr core::DataItemGetter<cat048::TargetReportDescriptor, std::uint8_t> kBaseGetters[] = {
    {kI048020TypMask,
     [](const cat048::TargetReportDescriptor &value) -> std::uint8_t {
         return static_cast<std::uint8_t>(value.type);
     }},
    {kI048020SimMask,
     [](const cat048::TargetReportDescriptor &value) -> std::uint8_t {
         return static_cast<std::uint8_t>(value.sim);
     }},
    {kI048020RdpMask,
     [](const cat048::TargetReportDescriptor &value) -> std::uint8_t {
         return static_cast<std::uint8_t>(value.rdp_chain);
     }},
    {kI048020SpiMask,
     [](const cat048::TargetReportDescriptor &value) -> std::uint8_t {
         return static_cast<std::uint8_t>(value.spi);
     }},
    {kI048020RabMask, [](const cat048::TargetReportDescriptor &value) -> std::uint8_t {
         return static_cast<std::uint8_t>(value.rab);
     }}};

constexpr core::DataItemGetter<cat048::TargetReportDescriptorExtension1, std::uint8_t>
    kExt1Getters[] = {{kI048020Ext1TstMask,
                       [](const cat048::TargetReportDescriptorExtension1 &value) -> std::uint8_t {
                           return value.tst;
                       }},
                      {kI048020Ext1ErrMask,
                       [](const cat048::TargetReportDescriptorExtension1 &value) -> std::uint8_t {
                           return value.err;
                       }},
                      {kI048020Ext1XppMask,
                       [](const cat048::TargetReportDescriptorExtension1 &value) -> std::uint8_t {
                           return value.xpp;
                       }},
                      {kI048020Ext1MeMask,
                       [](const cat048::TargetReportDescriptorExtension1 &value) -> std::uint8_t {
                           return value.me;
                       }},
                      {kI048020Ext1MiMask,
                       [](const cat048::TargetReportDescriptorExtension1 &value) -> std::uint8_t {
                           return value.mi;
                       }},
                      {kI048020Ext1FoeFriMask,
                       [](const cat048::TargetReportDescriptorExtension1 &value) -> std::uint8_t {
                           return static_cast<std::uint8_t>(value.foe_fri);
                       }}};

constexpr core::DataItemGetter<cat048::TargetReportDescriptorExtension2, std::uint8_t>
    kExt2Getters[] = {{kI048020Ext2AdsbMask,
                       [](const cat048::TargetReportDescriptorExtension2 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.adsb_information_available);
                       }},
                      {kI048020Ext2ScnMask,
                       [](const cat048::TargetReportDescriptorExtension2 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.scn_information_available);
                       }},
                      {kI048020Ext2PaiMask,
                       [](const cat048::TargetReportDescriptorExtension2 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.pai_information_available);
                       }}};

constexpr core::DataItemGetter<cat048::TargetReportDescriptorExtension3, std::uint8_t>
    kExt3Getters[] = {{kI048020Ext3AcasxvMask,
                       [](const cat048::TargetReportDescriptorExtension3 &value) -> std::uint8_t {
                           if (!value.acas_extended_version_code.has_value()) {
                               return 0;
                           }
                           return static_cast<std::uint8_t>(
                               kI048020Ext3AcasxvEpMask |
                               (*value.acas_extended_version_code & kI048020Ext3AcasxvValMask));
                       }},
                      {kI048020Ext3PoxprMask,
                       [](const cat048::TargetReportDescriptorExtension3 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.po_transponder_capability_supported);
                       }}};

constexpr core::DataItemGetter<cat048::TargetReportDescriptorExtension4, std::uint8_t>
    kExt4Getters[] = {{kI048020Ext4PoactMask,
                       [](const cat048::TargetReportDescriptorExtension4 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.po_active_for_current_plot);
                       }},
                      {kI048020Ext4DtfxprMask,
                       [](const cat048::TargetReportDescriptorExtension4 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.basic_dataflash_supported);
                       }},
                      {kI048020Ext4DtfactMask,
                       [](const cat048::TargetReportDescriptorExtension4 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.basic_dataflash_active_for_current_plot);
                       }}};

constexpr core::DataItemGetter<cat048::TargetReportDescriptorExtension5, std::uint8_t>
    kExt5Getters[] = {{kI048020Ext5IrmxprMask,
                       [](const cat048::TargetReportDescriptorExtension5 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.irm_transponder_capable);
                       }},
                      {kI048020Ext5IrmactMask,
                       [](const cat048::TargetReportDescriptorExtension5 &value) -> std::uint8_t {
                           return encodeOptionalBool(value.irm_active_for_current_plot);
                       }}};

cat048::TargetReportDescriptor decodeTargetReportDescriptor(core::AsterixStreamReader &reader) {
    using TargetReportDescriptorSetter =
        core::DataItemSetter<cat048::TargetReportDescriptor, std::uint8_t>;
    constexpr std::array<std::span<const TargetReportDescriptorSetter>, 6> fields = {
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

        core::setCategoryField(fields[octet_position], descriptor, octet);

        if ((octet & core::kFxMask) == 0) {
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

bool decodeI048_020(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {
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

void encodeI048_020(const cat048::TargetReportDescriptor &trd, std::vector<std::byte> &output) {
    std::array<std::uint8_t, 6> octets{};
    octets[0] = encodeFields(kBaseGetters, trd);
    std::size_t last_octet = 0;

    if (trd.extension_1) {
        octets[1] = encodeFields(kExt1Getters, *trd.extension_1);
        last_octet = 1;
    }
    if (trd.extension_2) {
        octets[2] = encodeFields(kExt2Getters, *trd.extension_2);
        last_octet = 2;
    }
    if (trd.extension_3) {
        octets[3] = encodeFields(kExt3Getters, *trd.extension_3);
        last_octet = 3;
    }
    if (trd.extension_4) {
        octets[4] = encodeFields(kExt4Getters, *trd.extension_4);
        last_octet = 4;
    }
    if (trd.extension_5) {
        octets[5] = encodeFields(kExt5Getters, *trd.extension_5);
        last_octet = 5;
    }

    std::array<std::byte, 6> encoded{};
    for (std::size_t i = 0; i <= last_octet; ++i) {
        encoded[i] = static_cast<std::byte>(octets[i] | (i < last_octet ? core::kFxMask : 0U));
    }
    output.insert(output.end(), encoded.begin(), encoded.begin() + last_octet + 1);
}

} // namespace decoder
} // namespace asterix
