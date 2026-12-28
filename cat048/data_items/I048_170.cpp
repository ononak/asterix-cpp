#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixProtocol.h"
#include "core/AsterixStreamReader.h"
#include "core/Utils.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace asterix::decoder {

namespace {
constexpr std::uint8_t kTrackStatusDataSize = 1;
constexpr std::uint8_t kCnfMask = 0x80;
constexpr std::uint8_t kRadMask = 0x60;
constexpr std::uint8_t kDouMask = 0x10;
constexpr std::uint8_t kMahMask = 0x08;
constexpr std::uint8_t kCdmMask = 0x06;

// First extension
constexpr std::uint8_t kTreMask = 0x80;
constexpr std::uint8_t kGhoMask = 0x40;
constexpr std::uint8_t kSupMask = 0x20;
constexpr std::uint8_t kTccMask = 0x10;

constexpr core::DataItemSetter<cat048::TrackStatus, uint8_t> kI048170Setter[] = {
    {.mask = kCnfMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.tentative = static_cast<bool>(value); }},
    {.mask = kRadMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.sensor = static_cast<cat048::TrackSensor>(value); }},
    {.mask = kDouMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.low_confidence = static_cast<bool>(value); }},
    {.mask = kMahMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.horizontal_manoeuvre = static_cast<bool>(value); }},
    {.mask = kCdmMask, .setter = [](cat048::TrackStatus &status, uint8_t value) {
         status.climbing_descending_mode = static_cast<cat048::ClimbingDescendingMode>(value);
     }}};

constexpr core::DataItemSetter<cat048::TrackStatus, uint8_t> kI048170SetterExtension[] = {
    {.mask = kTreMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.extension->end_of_track = static_cast<bool>(value); }},
    {.mask = kGhoMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.extension->ghost = static_cast<bool>(value); }},
    {.mask = kSupMask,
     .setter = [](cat048::TrackStatus &status,
                  uint8_t value) { status.extension->supplemented = static_cast<bool>(value); }},
    {.mask = kTccMask, .setter = [](cat048::TrackStatus &status, uint8_t value) {
         status.extension->slant_range_correction_and_projection = static_cast<bool>(value);
     }}};

constexpr core::DataItemGetter<cat048::TrackStatus, uint8_t> kI048170Getter[] = {
    {.mask = kCnfMask,
     .getter =
         [](const cat048::TrackStatus &status) { return static_cast<uint8_t>(status.tentative); }},
    {.mask = kRadMask,
     .getter =
         [](const cat048::TrackStatus &status) { return static_cast<uint8_t>(status.sensor); }},
    {.mask = kDouMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.low_confidence);
         }},
    {.mask = kMahMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.horizontal_manoeuvre);
         }},
    {.mask = kCdmMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.climbing_descending_mode);
         }},
    {.mask = core::kFxMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.extension.has_value() ? core::kFxMask : 0);
         }}

};

constexpr core::DataItemGetter<cat048::TrackStatus, uint8_t> kI048170GetterExtension[] = {
    {.mask = kTreMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.extension->end_of_track);
         }},
    {.mask = kGhoMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.extension->ghost);
         }},
    {.mask = kSupMask,
     .getter =
         [](const cat048::TrackStatus &status) {
             return static_cast<uint8_t>(status.extension->supplemented);
         }},
    {.mask = kTccMask, .getter = [](const cat048::TrackStatus &status) {
         return static_cast<uint8_t>(status.extension->slant_range_correction_and_projection);
     }}};

} // namespace

bool decodeI048_170(core::AsterixStreamReader &reader, cat048::Cat048Record &record) {

    try {
        auto raw = static_cast<uint8_t>(reader.readUnsignedBE(kTrackStatusDataSize));
        bool extended = static_cast<bool>(raw & core::kFxMask);

        cat048::TrackStatus status = {};

        core::setCategoryField(kI048170Setter, status, raw);
        if (extended) {
            auto raw_ext = static_cast<uint8_t>(reader.readUnsignedBE(kTrackStatusDataSize));
            status.extension.emplace();
            core::setCategoryField(kI048170SetterExtension, status, raw_ext);
        }
        record.track_status = status;
    } catch (const std::out_of_range &error) {
        std::cerr << "Error decoding I048/170: " << error.what() << std::endl;
        return false;
    }
    return true;
}

void encodeI048_170(const cat048::TrackStatus &status, std::vector<std::byte> &data) {

    auto encoded = core::getCategoryField<std::uint8_t>(kI048170Getter, status);
    data.push_back(static_cast<std::byte>(encoded));
    if (status.extension) {
        encoded = core::getCategoryField<std::uint8_t>(kI048170GetterExtension, status);
        data.push_back(static_cast<std::byte>(encoded));
    }
}

} // namespace asterix::decoder
