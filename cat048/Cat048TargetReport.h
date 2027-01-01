#ifndef CAT048_CAT048_TARGET_REPORT_H
#define CAT048_CAT048_TARGET_REPORT_H

#include "cat048/Types.h"
#include "cat_common/Types.h"
#include "core/CategoryRecord.h"
#include "core/WireFormat.h"

#include <optional>

namespace asterix {
namespace cat048 {

struct Cat048TargetReport : public asterix::core::CategoryRecord {
    Cat048TargetReport() { category = asterix::core::AsterixMessageCategory::Cat048; }
    Dsi dsi;
    TargetReportDescriptor target_report_descriptor;
    std::optional<WarningErrorConditions> warning_error_conditions;
    std::optional<MeasuredPositionInPolarCoordinates> measured_position_in_polar_coordinates;
    std::optional<CalculatedPositionInCartesianCoordinates>
        calculated_position_in_cartesian_coordinates;
    std::optional<Mode2Code> mode_2_code;
    std::optional<Mode3ACode> mode_3a_code;
    std::optional<FlightLevel> flight_level;
    std::optional<cat_common::TimeOfDay> time_of_day;
    std::optional<TrackNumber> track_number;
    std::optional<TrackStatus> track_status;
    std::optional<CalculatedTrackVelocityInPolarCoordinates>
        calculated_track_velocity_in_polar_coordinates;
    std::optional<TrackQuality> track_quality;
    std::optional<AircraftAddress> aircraft_address;
    std::optional<AircraftIdentification> aircraft_identification;
};

} // namespace cat048
} // namespace asterix

#endif // CAT048_CAT048_TARGET_REPORT_H