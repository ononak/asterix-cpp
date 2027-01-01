#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"
#include "core/WireFormat.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::data_items {

namespace {
constexpr std::uint8_t kPrimaryFieldSize = 1;

constexpr std::uint8_t kComFlagMask = 0x80;
constexpr std::uint8_t kComFieldSize = 1;
constexpr std::uint8_t kComNogoMask = 0x80;
constexpr std::uint8_t kComRdpcMask = 0x40;
constexpr std::uint8_t kComRdprMask = 0x20;
constexpr std::uint8_t kComOvlRdpMask = 0x10;
constexpr std::uint8_t kComOvlXmtMask = 0x08;
constexpr std::uint8_t kComMscMask = 0x04;
constexpr std::uint8_t kComTsvMask = 0x02;

constexpr std::uint8_t kPsrFlagMask = 0x10;
constexpr std::uint8_t kPsrFieldSize = 1;
constexpr std::uint8_t kPsrAntMask = 0x80;
constexpr std::uint8_t kPsrChABMask = 0x60;
constexpr std::uint8_t kPsrOvlMask = 0x10;
constexpr std::uint8_t kPsrMscMask = 0x08;

constexpr std::uint8_t kSsrFlagMask = 0x08;
constexpr std::uint8_t kSsrFieldSize = 1;
constexpr std::uint8_t kSsrAntMask = 0x80;
constexpr std::uint8_t kSsrChABMask = 0x60;
constexpr std::uint8_t kSsrOvlMask = 0x10;
constexpr std::uint8_t kSsrMscMask = 0x08;

constexpr std::uint8_t kMdsFlagMask = 0x04;
constexpr std::uint8_t kMdsFieldSize = 2;
constexpr std::uint16_t kMdsAntMask = 0x8000;
constexpr std::uint16_t kMdsChABMask = 0x6000;
constexpr std::uint16_t kMdsOvlMask = 0x1000;
constexpr std::uint16_t kMdsMscMask = 0x0800;
constexpr std::uint16_t kMdsScfMask = 0x0400;
constexpr std::uint16_t kMdsDlfMask = 0x0200;
constexpr std::uint16_t kMdsOvlScfMask = 0x0100;
constexpr std::uint16_t kMdsOvlDlfMask = 0x0080;

constexpr core::DataItemSetter<cat034::CommonSystemConfiguration, std::uint8_t>
    kComSubFieldSetters[]{
        {.mask = kComNogoMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration,
                      std::uint8_t value) { configuration.nogo = static_cast<bool>(value); }},
        {.mask = kComRdpcMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration,
                      std::uint8_t value) { configuration.rdpc = static_cast<bool>(value); }},
        {.mask = kComRdprMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration,
                      std::uint8_t value) { configuration.rdpr = static_cast<bool>(value); }},
        {.mask = kComOvlRdpMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration,
                      std::uint8_t value) { configuration.ovl_rdp = static_cast<bool>(value); }},
        {.mask = kComOvlXmtMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration,
                      std::uint8_t value) { configuration.ovl_xmt = static_cast<bool>(value); }},
        {.mask = kComMscMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration,
                      std::uint8_t value) { configuration.msc = static_cast<bool>(value); }},
        {.mask = kComTsvMask,
         .setter = [](cat034::CommonSystemConfiguration &configuration, std::uint8_t value) {
             configuration.tsv = static_cast<bool>(value);
         }}};

constexpr core::DataItemGetter<cat034::CommonSystemConfiguration, std::uint8_t>
    kComSubFieldGetters[]{
        {.mask = kComNogoMask,
         .getter =
             [](const cat034::CommonSystemConfiguration &configuration) {
                 return static_cast<std::uint8_t>(configuration.nogo);
             }},
        {.mask = kComRdpcMask,
         .getter =
             [](const cat034::CommonSystemConfiguration &configuration) {
                 return static_cast<std::uint8_t>(configuration.rdpc);
             }},
        {.mask = kComRdprMask,
         .getter =
             [](const cat034::CommonSystemConfiguration &configuration) {
                 return static_cast<std::uint8_t>(configuration.rdpr);
             }},
        {.mask = kComOvlRdpMask,
         .getter =
             [](const cat034::CommonSystemConfiguration &configuration) {
                 return static_cast<std::uint8_t>(configuration.ovl_rdp);
             }},
        {.mask = kComOvlXmtMask,
         .getter =
             [](const cat034::CommonSystemConfiguration &configuration) {
                 return static_cast<std::uint8_t>(configuration.ovl_xmt);
             }},
        {.mask = kComMscMask,
         .getter =
             [](const cat034::CommonSystemConfiguration &configuration) {
                 return static_cast<std::uint8_t>(configuration.msc);
             }},
        {.mask = kComTsvMask, .getter = [](const cat034::CommonSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.tsv);
         }}};

constexpr core::DataItemSetter<cat034::PsrSystemConfiguration, std::uint8_t> kPsrSubFieldSetters[]{
    {.mask = kPsrAntMask,
     .setter = [](cat034::PsrSystemConfiguration &configuration,
                  std::uint8_t value) { configuration.ant = static_cast<bool>(value); }},
    {.mask = kPsrChABMask,
     .setter =
         [](cat034::PsrSystemConfiguration &configuration, std::uint8_t value) {
             configuration.ch_a_b = static_cast<cat034::PsrChannelSelection>(value);
         }},
    {.mask = kPsrOvlMask,
     .setter = [](cat034::PsrSystemConfiguration &configuration,
                  std::uint8_t value) { configuration.ovl = static_cast<bool>(value); }},
    {.mask = kPsrMscMask,
     .setter = [](cat034::PsrSystemConfiguration &configuration, std::uint8_t value) {
         configuration.msc = static_cast<bool>(value);
     }}};

constexpr core::DataItemGetter<cat034::PsrSystemConfiguration, std::uint8_t> kPsrSubFieldGetters[]{
    {.mask = kPsrAntMask,
     .getter =
         [](const cat034::PsrSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.ant);
         }},
    {.mask = kPsrChABMask,
     .getter =
         [](const cat034::PsrSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.ch_a_b);
         }},
    {.mask = kPsrOvlMask,
     .getter =
         [](const cat034::PsrSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.ovl);
         }},
    {.mask = kPsrMscMask, .getter = [](const cat034::PsrSystemConfiguration &configuration) {
         return static_cast<std::uint8_t>(configuration.msc);
     }}};

constexpr core::DataItemSetter<cat034::SsrSystemConfiguration, std::uint8_t> kSsrSubFieldSetters[]{
    {.mask = kSsrAntMask,
     .setter = [](cat034::SsrSystemConfiguration &configuration,
                  std::uint8_t value) { configuration.ant = static_cast<bool>(value); }},
    {.mask = kSsrChABMask,
     .setter =
         [](cat034::SsrSystemConfiguration &configuration, std::uint8_t value) {
             configuration.ch_a_b = static_cast<cat034::SsrModeSChannelSelection>(value);
         }},
    {.mask = kSsrOvlMask,
     .setter = [](cat034::SsrSystemConfiguration &configuration,
                  std::uint8_t value) { configuration.ovl = static_cast<bool>(value); }},
    {.mask = kSsrMscMask,
     .setter = [](cat034::SsrSystemConfiguration &configuration, std::uint8_t value) {
         configuration.msc = static_cast<bool>(value);
     }}};

constexpr core::DataItemGetter<cat034::SsrSystemConfiguration, std::uint8_t> kSsrSubFieldGetters[]{
    {.mask = kSsrAntMask,
     .getter =
         [](const cat034::SsrSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.ant);
         }},
    {.mask = kSsrChABMask,
     .getter =
         [](const cat034::SsrSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.ch_a_b);
         }},
    {.mask = kSsrOvlMask,
     .getter =
         [](const cat034::SsrSystemConfiguration &configuration) {
             return static_cast<std::uint8_t>(configuration.ovl);
         }},
    {.mask = kSsrMscMask, .getter = [](const cat034::SsrSystemConfiguration &configuration) {
         return static_cast<std::uint8_t>(configuration.msc);
     }}};

constexpr core::DataItemSetter<cat034::ModeSSystemConfiguration, std::uint16_t>
    kMdsSubFieldSetters[]{
        {.mask = kMdsAntMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration,
                      std::uint16_t value) { configuration.ant = static_cast<bool>(value); }},
        {.mask = kMdsChABMask,
         .setter =
             [](cat034::ModeSSystemConfiguration &configuration, std::uint16_t value) {
                 configuration.ch_a_b = static_cast<cat034::SsrModeSChannelSelection>(value);
             }},
        {.mask = kMdsOvlMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration,
                      std::uint16_t value) { configuration.ovl_sur = static_cast<bool>(value); }},
        {.mask = kMdsMscMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration,
                      std::uint16_t value) { configuration.msc = static_cast<bool>(value); }},
        {.mask = kMdsScfMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration,
                      std::uint16_t value) { configuration.scf = static_cast<bool>(value); }},
        {.mask = kMdsDlfMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration,
                      std::uint16_t value) { configuration.dlf = static_cast<bool>(value); }},
        {.mask = kMdsOvlScfMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration,
                      std::uint16_t value) { configuration.ovl_scf = static_cast<bool>(value); }},
        {.mask = kMdsOvlDlfMask,
         .setter = [](cat034::ModeSSystemConfiguration &configuration, std::uint16_t value) {
             configuration.ovl_dlf = static_cast<bool>(value);
         }}};

constexpr core::DataItemGetter<cat034::ModeSSystemConfiguration, std::uint16_t>
    kMdsSubFieldGetters[]{{.mask = kMdsAntMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.ant);
                               }},
                          {.mask = kMdsChABMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.ch_a_b);
                               }},
                          {.mask = kMdsOvlMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.ovl_sur);
                               }},
                          {.mask = kMdsMscMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.msc);
                               }},
                          {.mask = kMdsScfMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.scf);
                               }},
                          {.mask = kMdsDlfMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.dlf);
                               }},
                          {.mask = kMdsOvlScfMask,
                           .getter =
                               [](const cat034::ModeSSystemConfiguration &configuration) {
                                   return static_cast<std::uint16_t>(configuration.ovl_scf);
                               }},
                          {.mask = kMdsOvlDlfMask,
                           .getter = [](const cat034::ModeSSystemConfiguration &configuration) {
                               return static_cast<std::uint16_t>(configuration.ovl_dlf);
                           }}};

} // namespace

bool readI034_050(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {

    try {
        record.system_configuration_and_status.emplace();
        const auto raw_primary_subfield = reader.readUnsignedBE(kPrimaryFieldSize);
        if (raw_primary_subfield & kComFlagMask) {
            const auto raw_com_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kComFieldSize));
            cat034::CommonSystemConfiguration com{};
            setCategoryField(kComSubFieldSetters, com, raw_com_subfield);
            record.system_configuration_and_status->com = com;
        }
        if (raw_primary_subfield & kPsrFlagMask) {
            const auto raw_psr_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kPsrFieldSize));
            cat034::PsrSystemConfiguration psr{};
            setCategoryField(kPsrSubFieldSetters, psr, raw_psr_subfield);
            record.system_configuration_and_status->psr = psr;
        }
        if (raw_primary_subfield & kSsrFlagMask) {
            const auto raw_ssr_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kSsrFieldSize));
            cat034::SsrSystemConfiguration ssr{};
            setCategoryField(kSsrSubFieldSetters, ssr, raw_ssr_subfield);
            record.system_configuration_and_status->ssr = ssr;
        }
        if (raw_primary_subfield & kMdsFlagMask) {
            const auto raw_mds_subfield =
                static_cast<std::uint16_t>(reader.readUnsignedBE(kMdsFieldSize));
            cat034::ModeSSystemConfiguration mds{};
            setCategoryField(kMdsSubFieldSetters, mds, raw_mds_subfield);
            record.system_configuration_and_status->mds = mds;
        }
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void writeI034_050(const cat034::SystemConfigurationAndStatus &system_configuration_and_status,
                   std::vector<std::byte> &data) {
    std::uint8_t primary_subfield = 0;
    data.push_back(static_cast<std::byte>(primary_subfield));
    const std::size_t primary_subfield_index = data.size() - 1;

    if (system_configuration_and_status.com) {
        primary_subfield |= kComFlagMask;
        const auto raw_com_subfield = getCategoryField<std::uint8_t>(
            kComSubFieldGetters, *system_configuration_and_status.com);
        // Append raw_com_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_com_subfield));
    }
    if (system_configuration_and_status.psr) {
        primary_subfield |= kPsrFlagMask;
        const auto raw_psr_subfield = getCategoryField<std::uint8_t>(
            kPsrSubFieldGetters, *system_configuration_and_status.psr);
        // Append raw_psr_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_psr_subfield));
    }
    if (system_configuration_and_status.ssr) {
        primary_subfield |= kSsrFlagMask;
        const auto raw_ssr_subfield = getCategoryField<std::uint8_t>(
            kSsrSubFieldGetters, *system_configuration_and_status.ssr);
        // Append raw_ssr_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_ssr_subfield));
    }
    if (system_configuration_and_status.mds) {
        primary_subfield |= kMdsFlagMask;
        const auto raw_mds_subfield = getCategoryField<std::uint16_t>(
            kMdsSubFieldGetters, *system_configuration_and_status.mds);
        // Append raw_mds_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_mds_subfield >> core::kOctetBits));
        data.push_back(static_cast<std::byte>(raw_mds_subfield & core::kOctetMask));
    }
    data[primary_subfield_index] = static_cast<std::byte>(primary_subfield);
}

} // namespace asterix::data_items
