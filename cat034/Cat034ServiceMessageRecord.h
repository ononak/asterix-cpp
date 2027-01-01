#ifndef CAT034_CAT034_SERVICE_MESSAGE_RECORD_H
#define CAT034_CAT034_SERVICE_MESSAGE_RECORD_H

#include "cat034/Types.h"
#include "cat_common/Types.h"
#include "core/CategoryRecord.h"
#include "core/WireFormat.h"

#include <optional>
#include <vector>

namespace asterix::cat034 {

struct Cat034ServiceMessageRecord : public core::CategoryRecord {
    Cat034ServiceMessageRecord() { category = core::AsterixMessageCategory::Cat034; }

    Dsi dsi;
    MessageType message_type = MessageType::NorthMarker;
    std::optional<SectorNumber> sector_number;
    std::optional<cat_common::TimeOfDay> time_of_day;
    std::optional<AntennaRotationPeriod> antenna_rotation_period;
    std::optional<SystemConfigurationAndStatus> system_configuration_and_status;
    std::optional<SystemProcessingMode> system_processing_mode;
    std::optional<std::vector<MessageCountValue>> message_count_values;
    std::optional<CollimationError> collimation_error;
    std::optional<DataSourcePosition> data_source_position;
};

} // namespace asterix::cat034

#endif // CAT034_CAT034_SERVICE_MESSAGE_RECORD_H
