#ifndef CAT048_DATA_ITEMS_CAT048DATAITEMS_H
#define CAT048_DATA_ITEMS_CAT048DATAITEMS_H

#include <cstddef>
#include <vector>

namespace asterix::core {
class AsterixStreamReader;
} // namespace asterix::core

namespace asterix::cat_common {
struct Dsi;
struct TimeOfDay;
} // namespace asterix::cat_common

namespace asterix::cat048 {
struct AircraftAddress;
struct AircraftIdentification;
struct CalculatedPositionInCartesianCoordinates;
struct CalculatedTrackVelocityInPolarCoordinates;
struct Cat048Record;
struct FlightLevel;
struct MeasuredPositionInPolarCoordinates;
struct Mode2Code;
struct Mode3ACode;
struct TargetReportDescriptor;
struct TrackNumber;
struct TrackQuality;
struct TrackStatus;
struct WarningErrorConditions;
} // namespace asterix::cat048

namespace asterix::decoder {

[[nodiscard]] bool decodeI048_010(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_020(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_030(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_040(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_042(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_050(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_070(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_090(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_140(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_161(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_170(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_200(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_210(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_220(core::AsterixStreamReader &reader, cat048::Cat048Record &record);
[[nodiscard]] bool decodeI048_240(core::AsterixStreamReader &reader, cat048::Cat048Record &record);

void encodeI048_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output);
void encodeI048_020(const cat048::TargetReportDescriptor &trd, std::vector<std::byte> &output);
void encodeI048_030(const cat048::WarningErrorConditions &conditions,
                    std::vector<std::byte> &output);
void encodeI048_040(const cat048::MeasuredPositionInPolarCoordinates &position,
                    std::vector<std::byte> &output);
void encodeI048_042(const cat048::CalculatedPositionInCartesianCoordinates &position,
                    std::vector<std::byte> &output);
void encodeI048_050(const cat048::Mode2Code &mode_2_code, std::vector<std::byte> &output);
void encodeI048_070(const cat048::Mode3ACode &mode_3a_code, std::vector<std::byte> &output);
void encodeI048_090(const cat048::FlightLevel &flight_level, std::vector<std::byte> &output);
void encodeI048_140(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output);
void encodeI048_161(const cat048::TrackNumber &track_number, std::vector<std::byte> &output);
void encodeI048_170(const cat048::TrackStatus &track_status, std::vector<std::byte> &output);
void encodeI048_200(const cat048::CalculatedTrackVelocityInPolarCoordinates &velocity,
                    std::vector<std::byte> &output);
void encodeI048_210(const cat048::TrackQuality &track_quality, std::vector<std::byte> &output);
void encodeI048_220(const cat048::AircraftAddress &aircraft_address,
                    std::vector<std::byte> &output);
void encodeI048_240(const cat048::AircraftIdentification &aircraft_identification,
                    std::vector<std::byte> &output);

} // namespace asterix::decoder

#endif // CAT048_DATA_ITEMS_CAT048DATAITEMS_H
