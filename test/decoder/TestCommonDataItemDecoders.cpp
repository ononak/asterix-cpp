#include "cat_common/Types.h"
#include "cat_common/data_items/DataSourceIdentifier.h"
#include "cat_common/data_items/TimeOfDay.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace asterix::cat_common::data_items {

TEST(DataSourceIdentifierTest, DecodesDataSourceIdentifier) {
    const std::array bytes{std::byte{0x05}, std::byte{0x0A}};
    core::AsterixStreamReader reader{bytes};

    const auto dsi = decodeDsi(reader);

    EXPECT_EQ(dsi.sac, 0x05);
    EXPECT_EQ(dsi.sic, 0x0A);
    EXPECT_EQ(reader.offset(), 2u);
}

TEST(DataSourceIdentifierTest, AppendsEncodedDsiToOutput) {
    std::vector<std::byte> output{std::byte{0x42}};
    encodeDsi({0x00, 0xFF}, output);

    const std::vector expected{std::byte{0x42}, std::byte{0x00}, std::byte{0xFF}};
    EXPECT_EQ(output, expected);
}

TEST(DataSourceIdentifierTest, RoundTripsDsi) {
    const Dsi original{0x05, 0x0A};
    std::vector<std::byte> output;
    encodeDsi(original, output);

    core::AsterixStreamReader reader{output};
    const auto decoded = decodeDsi(reader);
    EXPECT_EQ(decoded.sac, original.sac);
    EXPECT_EQ(decoded.sic, original.sic);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeDsi(decoded, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(TimeOfDayTest, DecodesFractionalSeconds) {
    const std::array bytes{std::byte{0x00}, std::byte{0x00}, std::byte{0xC0}};
    core::AsterixStreamReader reader{bytes};

    const auto time_of_day = decodeTimeOfDay(reader);

    EXPECT_DOUBLE_EQ(time_of_day.seconds_since_midnight, 1.5);
    EXPECT_EQ(reader.remaining(), 0U);
}

TEST(TimeOfDayTest, EncodesAndRoundTripsTimeOfDay) {
    const TimeOfDay original{.seconds_since_midnight = 1.5};
    std::vector<std::byte> output;

    encodeTimeOfDay(original, output);
    const std::vector expected{std::byte{0x00}, std::byte{0x00}, std::byte{0xC0}};
    EXPECT_EQ(output, expected);

    core::AsterixStreamReader reader{output};
    const auto decoded = decodeTimeOfDay(reader);
    EXPECT_DOUBLE_EQ(decoded.seconds_since_midnight, original.seconds_since_midnight);

    std::vector<std::byte> reencoded;
    encodeTimeOfDay(decoded, reencoded);
    EXPECT_EQ(reencoded, output);
}

TEST(TimeOfDayTest, PropagatesTruncatedDataError) {
    const std::array truncated{std::byte{0x00}, std::byte{0x00}};
    core::AsterixStreamReader truncated_reader{truncated};

    EXPECT_THROW((void)decodeTimeOfDay(truncated_reader), std::out_of_range);
    EXPECT_EQ(truncated_reader.offset(), 0U);
}

TEST(TimeOfDayTest, ConvertsDataWithoutDayRangeValidation) {
    const std::array bytes{std::byte{0xA8}, std::byte{0xC0}, std::byte{0x00}};
    core::AsterixStreamReader reader{bytes};

    const auto time_of_day = decodeTimeOfDay(reader);

    EXPECT_DOUBLE_EQ(time_of_day.seconds_since_midnight, 86400.0);
    EXPECT_EQ(reader.remaining(), 0U);
}

} // namespace asterix::cat_common::data_items
