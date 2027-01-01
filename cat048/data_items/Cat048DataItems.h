#ifndef CAT048_DATA_ITEMS_CAT048DATAITEMS_H
#define CAT048_DATA_ITEMS_CAT048DATAITEMS_H

#include "cat048/Types.h"

#include <cstddef>
#include <vector>

namespace asterix::core {
class BufferReader;
} // namespace asterix::core

namespace asterix::cat_common {
struct Dsi;
struct TimeOfDay;
} // namespace asterix::cat_common

namespace asterix::cat048 {
struct CalculatedPositionInCartesianCoordinates;
struct CalculatedTrackVelocityInPolarCoordinates;
struct Cat048TargetReport;
struct FlightLevel;
struct MeasuredPositionInPolarCoordinates;
struct Mode2Code;
struct Mode3ACode;
struct TargetReportDescriptor;
struct TrackQuality;
struct TrackStatus;
} // namespace asterix::cat048

namespace asterix::data_items {

[[nodiscard]] bool readI048_010(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_020(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_030(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_040(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_042(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_050(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_070(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_090(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_140(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_161(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_170(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_200(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_210(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_220(core::BufferReader &reader, cat048::Cat048TargetReport &record);
[[nodiscard]] bool readI048_240(core::BufferReader &reader, cat048::Cat048TargetReport &record);

void writeI048_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output);
void writeI048_020(const cat048::TargetReportDescriptor &trd, std::vector<std::byte> &output);
void writeI048_030(const cat048::WarningErrorConditions &conditions,
                   std::vector<std::byte> &output);
void writeI048_040(const cat048::MeasuredPositionInPolarCoordinates &position,
                   std::vector<std::byte> &output);
void writeI048_042(const cat048::CalculatedPositionInCartesianCoordinates &position,
                   std::vector<std::byte> &output);
void writeI048_050(const cat048::Mode2Code &mode_2_code, std::vector<std::byte> &output);
void writeI048_070(const cat048::Mode3ACode &mode_3a_code, std::vector<std::byte> &output);
void writeI048_090(const cat048::FlightLevel &flight_level, std::vector<std::byte> &output);
void writeI048_140(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output);
void writeI048_161(const cat048::TrackNumber &track_number, std::vector<std::byte> &output);
void writeI048_170(const cat048::TrackStatus &track_status, std::vector<std::byte> &output);
void writeI048_200(const cat048::CalculatedTrackVelocityInPolarCoordinates &velocity,
                   std::vector<std::byte> &output);
void writeI048_210(const cat048::TrackQuality &track_quality, std::vector<std::byte> &output);
void writeI048_220(const cat048::AircraftAddress &aircraft_address, std::vector<std::byte> &output);
void writeI048_240(const cat048::AircraftIdentification &aircraft_identification,
                   std::vector<std::byte> &output);

} // namespace asterix::data_items

#endif // CAT048_DATA_ITEMS_CAT048DATAITEMS_H
