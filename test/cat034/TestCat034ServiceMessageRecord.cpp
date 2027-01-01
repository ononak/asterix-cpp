#include "cat034/Cat034ServiceMessageRecord.h"

#include <gtest/gtest.h>

namespace asterix::cat034 {

TEST(Cat034ServiceMessageRecordTest, InitializesCategoryAndItemDefaults) {
    const Cat034ServiceMessageRecord record;

    EXPECT_EQ(record.category, core::AsterixMessageCategory::Cat034);
    EXPECT_EQ(record.message_type, MessageType::NorthMarker);
    EXPECT_FALSE(record.sector_number);
    EXPECT_FALSE(record.time_of_day);
    EXPECT_FALSE(record.antenna_rotation_period);
    EXPECT_FALSE(record.system_configuration_and_status);
    EXPECT_FALSE(record.system_processing_mode);
    EXPECT_FALSE(record.message_count_values);
    EXPECT_FALSE(record.collimation_error);
    EXPECT_FALSE(record.data_source_position);
}

} // namespace asterix::cat034
