#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::decoder {

TEST(I048170Test, EncodesAndRoundTripsBaseStatus) {
    const cat048::TrackStatus original{
        .tentative = true,
        .sensor = cat048::TrackSensor::SsrOrModeS,
        .low_confidence = true,
        .horizontal_manoeuvre = true,
        .climbing_descending_mode = cat048::ClimbingDescendingMode::Descending,
        .extension = {},
    };
    const std::vector expected{std::byte{0xDC}};
    std::vector<std::byte> output;

    encodeI048_170(original, output);
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{expected};
    cat048::Cat048Record record;
    record.track_status.emplace().extension.emplace();
    ASSERT_TRUE(decodeI048_170(reader, record));
    ASSERT_TRUE(record.track_status);
    EXPECT_TRUE(record.track_status->tentative);
    EXPECT_EQ(record.track_status->sensor, original.sensor);
    EXPECT_TRUE(record.track_status->low_confidence);
    EXPECT_TRUE(record.track_status->horizontal_manoeuvre);
    EXPECT_EQ(record.track_status->climbing_descending_mode, original.climbing_descending_mode);
    EXPECT_FALSE(record.track_status->extension);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_170(*record.track_status, reencoded);
    EXPECT_EQ(reencoded, expected);
}

TEST(I048170Test, EncodesAndRoundTripsExtendedStatus) {
    const cat048::TrackStatus original{
        .tentative = true,
        .sensor = cat048::TrackSensor::SsrOrModeS,
        .low_confidence = true,
        .horizontal_manoeuvre = true,
        .climbing_descending_mode = cat048::ClimbingDescendingMode::Descending,
        .extension =
            cat048::TrackStatusExtension{
                .end_of_track = true,
                .ghost = false,
                .supplemented = true,
                .slant_range_correction_and_projection = false,
            },
    };
    const std::vector expected{std::byte{0xDD}, std::byte{0xA0}};
    std::vector<std::byte> output;

    encodeI048_170(original, output);
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{expected};
    cat048::Cat048Record record;
    ASSERT_TRUE(decodeI048_170(reader, record));
    ASSERT_TRUE(record.track_status);
    EXPECT_TRUE(record.track_status->tentative);
    EXPECT_EQ(record.track_status->sensor, original.sensor);
    EXPECT_TRUE(record.track_status->low_confidence);
    EXPECT_TRUE(record.track_status->horizontal_manoeuvre);
    EXPECT_EQ(record.track_status->climbing_descending_mode, original.climbing_descending_mode);
    ASSERT_TRUE(record.track_status->extension);
    EXPECT_TRUE(record.track_status->extension->end_of_track);
    EXPECT_FALSE(record.track_status->extension->ghost);
    EXPECT_TRUE(record.track_status->extension->supplemented);
    EXPECT_FALSE(record.track_status->extension->slant_range_correction_and_projection);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_170(*record.track_status, reencoded);
    EXPECT_EQ(reencoded, expected);
}

TEST(I048170Test, RejectsTruncatedExtensionWithoutChangingRecord) {
    const std::array bytes{std::byte{0xDD}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;
    record.track_status.emplace().sensor = cat048::TrackSensor::Psr;

    EXPECT_FALSE(decodeI048_170(reader, record));
    ASSERT_TRUE(record.track_status);
    EXPECT_EQ(record.track_status->sensor, cat048::TrackSensor::Psr);
    EXPECT_FALSE(record.track_status->extension);
}

} // namespace asterix::decoder
