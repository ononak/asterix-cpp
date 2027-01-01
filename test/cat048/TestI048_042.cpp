#include "cat048/data_items/Cat048DataItems.h"

#include "cat048/Cat048TargetReport.h"
#include "cat048/Types.h"
#include "core/BufferReader.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <span>
#include <vector>

namespace asterix::data_items {

TEST(I048042Test, EncodesAndRoundTripsSignedCoordinates) {
    const cat048::CalculatedPositionInCartesianCoordinates original{.x_m = -1852.0, .y_m = 1852.0};
    std::vector<std::byte> output{std::byte{0xAA}};

    writeI048_042(original, output);

    const std::vector expected{std::byte{0xAA}, std::byte{0xFF}, std::byte{0x80}, std::byte{0x00},
                               std::byte{0x80}};
    ASSERT_EQ(output, expected);

    core::BufferReader reader{std::span{output}.subspan(1)};
    cat048::Cat048TargetReport record;
    ASSERT_TRUE(readI048_042(reader, record));
    ASSERT_TRUE(record.calculated_position_in_cartesian_coordinates);
    EXPECT_DOUBLE_EQ(record.calculated_position_in_cartesian_coordinates->x_m, original.x_m);
    EXPECT_DOUBLE_EQ(record.calculated_position_in_cartesian_coordinates->y_m, original.y_m);
    EXPECT_EQ(reader.remaining(), 0U);
}

} // namespace asterix::data_items
