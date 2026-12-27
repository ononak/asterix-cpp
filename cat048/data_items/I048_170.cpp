#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat48Record.h"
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

// First extention
constexpr std::uint8_t kTreMask = 0x80;
constexpr std::uint8_t kGhoMask = 0x40;
constexpr std::uint8_t kSupMask = 0x20;
constexpr std::uint8_t kTccMask = 0x10;

constexpr DataItemSetter<cat048::TrackStatus, uint8_t> kI048_170Setter[] = {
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

constexpr DataItemSetter<cat048::TrackStatus, uint8_t> kI048_170SetterExtention[] = {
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

constexpr DataItemGetter<cat048::TrackStatus, uint8_t> kI048_170Getter[] = {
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

constexpr DataItemGetter<cat048::TrackStatus, uint8_t> kI048_170GetterExtention[] = {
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

bool decodeI048_170(core::AsterixStreamReader &reader, cat048::Cat48Record &record) {

    try {
        auto raw = static_cast<uint8_t>(reader.readUnsignedBE(kTrackStatusDataSize));
        bool extended = static_cast<bool>(raw & core::kFxMask);

        cat048::TrackStatus status = {};

        setCategoryField(kI048_170Setter, status, raw);
        if (extended) {
            auto raw_ext = static_cast<uint8_t>(reader.readUnsignedBE(kTrackStatusDataSize));
            status.extension.emplace();
            setCategoryField(kI048_170SetterExtention, status, raw_ext);
        }
        record.track_status = status;
    } catch (const std::out_of_range &error) {
        std::cerr << "Error decoding I048/170: " << error.what() << std::endl;
        return false;
    }
    return true;
}

void encodeI048_170(const cat048::TrackStatus &status, std::vector<std::byte> &data) {

    auto encoded = getCategoryField<std::uint8_t>(kI048_170Getter, status);
    data.push_back(static_cast<std::byte>(encoded));
    if (status.extension) {
        encoded = getCategoryField<std::uint8_t>(kI048_170GetterExtention, status);
        data.push_back(static_cast<std::byte>(encoded));
    }
}

} // namespace asterix::decoder
