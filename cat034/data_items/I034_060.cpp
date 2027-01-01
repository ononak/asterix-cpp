#include "cat034/data_items/Cat034DataItems.h"

#include "cat034/Cat034ServiceMessageRecord.h"
#include "cat034/Types.h"
#include "core/BufferReader.h"
#include "core/Utils.h"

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
constexpr std::uint8_t kComRedRdpMask = 0x70;
constexpr std::uint8_t kComRedXmtMask = 0x0E;

constexpr std::uint8_t kPsrFlagMask = 0x10;
constexpr std::uint8_t kPsrFieldSize = 1;
constexpr std::uint8_t kPsrPolMask = 0x80;
constexpr std::uint8_t kPsrRedRadMask = 0x70;
constexpr std::uint8_t kPsrStcMask = 0x0C;

constexpr std::uint8_t kSsrFlagMask = 0x08;
constexpr std::uint8_t kSsrFieldSize = 1;
constexpr std::uint8_t kSsrRedRadMask = 0xE0;

constexpr std::uint8_t kMdsFlagMask = 0x04;
constexpr std::uint8_t kMdsFieldSize = 1;
constexpr std::uint8_t kMdsRedRadMask = 0xE0;
constexpr std::uint8_t kMdsCluMask = 0x10;

constexpr core::DataItemSetter<cat034::CommonSystemProcessingMode, std::uint8_t>
    kComSubFieldSetters[]{
        {.mask = kComRedRdpMask,
         .setter =
             [](cat034::CommonSystemProcessingMode &processing_mode, std::uint8_t value) {
                 processing_mode.red_rdp = static_cast<cat034::ReductionStep>(value);
             }},
        {.mask = kComRedXmtMask,
         .setter = [](cat034::CommonSystemProcessingMode &processing_mode, std::uint8_t value) {
             processing_mode.red_xmt = static_cast<cat034::ReductionStep>(value);
         }}};

constexpr core::DataItemGetter<cat034::CommonSystemProcessingMode, std::uint8_t>
    kComSubFieldGetters[]{{.mask = kComRedRdpMask,
                           .getter =
                               [](const cat034::CommonSystemProcessingMode &processing_mode) {
                                   return static_cast<std::uint8_t>(processing_mode.red_rdp);
                               }},
                          {.mask = kComRedXmtMask,
                           .getter = [](const cat034::CommonSystemProcessingMode &processing_mode) {
                               return static_cast<std::uint8_t>(processing_mode.red_xmt);
                           }}};

constexpr core::DataItemSetter<cat034::PsrSystemProcessingMode, std::uint8_t> kPsrSubFieldSetters[]{
    {.mask = kPsrPolMask,
     .setter = [](cat034::PsrSystemProcessingMode &processing_mode,
                  std::uint8_t value) { processing_mode.pol = static_cast<bool>(value); }},
    {.mask = kPsrRedRadMask,
     .setter =
         [](cat034::PsrSystemProcessingMode &processing_mode, std::uint8_t value) {
             processing_mode.red_rad = static_cast<cat034::ReductionStep>(value);
         }},
    {.mask = kPsrStcMask,
     .setter = [](cat034::PsrSystemProcessingMode &processing_mode, std::uint8_t value) {
         processing_mode.stc = static_cast<cat034::StcMap>(value);
     }}};

constexpr core::DataItemGetter<cat034::PsrSystemProcessingMode, std::uint8_t> kPsrSubFieldGetters[]{
    {.mask = kPsrPolMask,
     .getter =
         [](const cat034::PsrSystemProcessingMode &processing_mode) {
             return static_cast<std::uint8_t>(processing_mode.pol);
         }},
    {.mask = kPsrRedRadMask,
     .getter =
         [](const cat034::PsrSystemProcessingMode &processing_mode) {
             return static_cast<std::uint8_t>(processing_mode.red_rad);
         }},
    {.mask = kPsrStcMask, .getter = [](const cat034::PsrSystemProcessingMode &processing_mode) {
         return static_cast<std::uint8_t>(processing_mode.stc);
     }}};

constexpr core::DataItemSetter<cat034::SsrSystemProcessingMode, std::uint8_t> kSsrSubFieldSetters[]{
    {.mask = kSsrRedRadMask,
     .setter = [](cat034::SsrSystemProcessingMode &processing_mode, std::uint8_t value) {
         processing_mode.red_rad = static_cast<cat034::ReductionStep>(value);
     }}};

constexpr core::DataItemGetter<cat034::SsrSystemProcessingMode, std::uint8_t> kSsrSubFieldGetters[]{
    {.mask = kSsrRedRadMask, .getter = [](const cat034::SsrSystemProcessingMode &processing_mode) {
         return static_cast<std::uint8_t>(processing_mode.red_rad);
     }}};

constexpr core::DataItemSetter<cat034::ModeSSystemProcessingMode, std::uint8_t>
    kMdsSubFieldSetters[]{
        {.mask = kMdsRedRadMask,
         .setter =
             [](cat034::ModeSSystemProcessingMode &processing_mode, std::uint8_t value) {
                 processing_mode.red_rad = static_cast<cat034::ReductionStep>(value);
             }},
        {.mask = kMdsCluMask,
         .setter = [](cat034::ModeSSystemProcessingMode &processing_mode, std::uint8_t value) {
             processing_mode.clu = static_cast<bool>(value);
         }}};

constexpr core::DataItemGetter<cat034::ModeSSystemProcessingMode, std::uint8_t>
    kMdsSubFieldGetters[]{{.mask = kMdsRedRadMask,
                           .getter =
                               [](const cat034::ModeSSystemProcessingMode &processing_mode) {
                                   return static_cast<std::uint8_t>(processing_mode.red_rad);
                               }},
                          {.mask = kMdsCluMask,
                           .getter = [](const cat034::ModeSSystemProcessingMode &processing_mode) {
                               return static_cast<std::uint8_t>(processing_mode.clu);
                           }}};

} // namespace

bool readI034_060(core::BufferReader &reader, cat034::Cat034ServiceMessageRecord &record) {
    try {
        record.system_processing_mode.emplace();
        const auto raw_primary_subfield = reader.readUnsignedBE(kPrimaryFieldSize);
        if (raw_primary_subfield & kComFlagMask) {
            const auto raw_com_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kComFieldSize));
            cat034::CommonSystemProcessingMode com{};
            setCategoryField(kComSubFieldSetters, com, raw_com_subfield);
            record.system_processing_mode->com = com;
        }
        if (raw_primary_subfield & kPsrFlagMask) {
            const auto raw_psr_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kPsrFieldSize));
            cat034::PsrSystemProcessingMode psr{};
            setCategoryField(kPsrSubFieldSetters, psr, raw_psr_subfield);
            record.system_processing_mode->psr = psr;
        }
        if (raw_primary_subfield & kSsrFlagMask) {
            const auto raw_ssr_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kSsrFieldSize));
            cat034::SsrSystemProcessingMode ssr{};
            setCategoryField(kSsrSubFieldSetters, ssr, raw_ssr_subfield);
            record.system_processing_mode->ssr = ssr;
        }
        if (raw_primary_subfield & kMdsFlagMask) {
            const auto raw_mds_subfield =
                static_cast<std::uint8_t>(reader.readUnsignedBE(kMdsFieldSize));
            cat034::ModeSSystemProcessingMode mds{};
            setCategoryField(kMdsSubFieldSetters, mds, raw_mds_subfield);
            record.system_processing_mode->mds = mds;
        }
    } catch (const std::out_of_range &error) {
        std::cerr << error.what() << '\n';
        return false;
    }
    return true;
}

void writeI034_060(const cat034::SystemProcessingMode &system_processing_mode,
                   std::vector<std::byte> &data) {
    std::uint8_t primary_subfield = 0;
    data.push_back(static_cast<std::byte>(primary_subfield));
    const std::size_t primary_subfield_index = data.size() - 1;

    if (system_processing_mode.com) {
        primary_subfield |= kComFlagMask;
        const auto raw_com_subfield =
            getCategoryField<std::uint8_t>(kComSubFieldGetters, *system_processing_mode.com);
        // Append raw_com_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_com_subfield));
    }
    if (system_processing_mode.psr) {
        primary_subfield |= kPsrFlagMask;
        const auto raw_psr_subfield =
            getCategoryField<std::uint8_t>(kPsrSubFieldGetters, *system_processing_mode.psr);
        // Append raw_psr_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_psr_subfield));
    }
    if (system_processing_mode.ssr) {
        primary_subfield |= kSsrFlagMask;
        const auto raw_ssr_subfield =
            getCategoryField<std::uint8_t>(kSsrSubFieldGetters, *system_processing_mode.ssr);
        // Append raw_ssr_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_ssr_subfield));
    }
    if (system_processing_mode.mds) {
        primary_subfield |= kMdsFlagMask;
        const auto raw_mds_subfield =
            getCategoryField<std::uint8_t>(kMdsSubFieldGetters, *system_processing_mode.mds);
        // Append raw_mds_subfield to the output vector
        data.push_back(static_cast<std::byte>(raw_mds_subfield));
    }
    data[primary_subfield_index] = static_cast<std::byte>(primary_subfield);
}

} // namespace asterix::data_items
