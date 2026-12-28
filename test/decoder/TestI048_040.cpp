#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048Record.h"
#include "cat048/Types.h"
#include "core/AsterixStreamReader.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <vector>

namespace asterix::decoder {

TEST(I048040Test, DecodesKnownBytes) {
    const std::array bytes{std::byte{0x01}, std::byte{0x00}, std::byte{0x40}, std::byte{0x00}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;

    ASSERT_TRUE(decodeI048_040(reader, record));
    ASSERT_TRUE(record.measured_position_in_polar_coordinates);
    EXPECT_NEAR(record.measured_position_in_polar_coordinates->rho_m, 1852.0, 1e-9);
    EXPECT_NEAR(record.measured_position_in_polar_coordinates->theta_degrees, 90.0, 1e-9);
    EXPECT_EQ(reader.offset(), 4U);
}

TEST(I048040Test, LeavesRecordUnchangedWhenInputIsTruncated) {
    const std::array bytes{std::byte{0x01}, std::byte{0x00}, std::byte{0x40}};
    core::AsterixStreamReader reader{bytes};
    cat048::Cat048Record record;
    record.measured_position_in_polar_coordinates =
        cat048::MeasuredPositionInPolarCoordinates{.rho_m = 100.0, .theta_degrees = 45.0};

    EXPECT_FALSE(decodeI048_040(reader, record));
    ASSERT_TRUE(record.measured_position_in_polar_coordinates);
    EXPECT_DOUBLE_EQ(record.measured_position_in_polar_coordinates->rho_m, 100.0);
    EXPECT_DOUBLE_EQ(record.measured_position_in_polar_coordinates->theta_degrees, 45.0);
}

TEST(I048040Test, EncodesKnownBytes) {
    cat048::MeasuredPositionInPolarCoordinates position;
    position.rho_m = 1852.0;
    position.theta_degrees = 90.0;
    std::vector<std::byte> output{std::byte{0xAA}};

    encodeI048_040(position, output);

    const std::vector expected{std::byte{0xAA}, std::byte{0x01}, std::byte{0x00}, std::byte{0x40},
                               std::byte{0x00}};
    EXPECT_EQ(output, expected);
}

TEST(I048040Test, EncodingKeepsLowTwoBytesOfRawValues) {
    const cat048::MeasuredPositionInPolarCoordinates position{.rho_m = 65537.0 * (1852.0 / 256.0),
                                                              .theta_degrees = 360.0};
    std::vector<std::byte> output;
    encodeI048_040(position, output);

    const std::vector expected{std::byte{0x00}, std::byte{0x01}, std::byte{0x00}, std::byte{0x00}};
    EXPECT_EQ(output, expected);
}

TEST(I048040Test, RoundTripsPolarPosition) {
    cat048::MeasuredPositionInPolarCoordinates original;
    original.rho_m = 256.0 * (1852.0 / 256.0);
    original.theta_degrees = 90.0;
    std::vector<std::byte> output;

    encodeI048_040(original, output);

    core::AsterixStreamReader reader{output};
    cat048::Cat048Record decoded;
    ASSERT_TRUE(decodeI048_040(reader, decoded));
    ASSERT_TRUE(decoded.measured_position_in_polar_coordinates);
    EXPECT_DOUBLE_EQ(decoded.measured_position_in_polar_coordinates->rho_m, original.rho_m);
    EXPECT_NEAR(decoded.measured_position_in_polar_coordinates->theta_degrees,
                original.theta_degrees, 1e-9);
    EXPECT_EQ(reader.remaining(), 0U);

    std::vector<std::byte> reencoded;
    encodeI048_040(*decoded.measured_position_in_polar_coordinates, reencoded);
    EXPECT_EQ(reencoded, output);
}

} // namespace asterix::decoder
