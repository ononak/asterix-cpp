#ifndef CAT034_DATA_ITEMS_CAT034DATAITEMS_H
#define CAT034_DATA_ITEMS_CAT034DATAITEMS_H

#include "cat034/Types.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace asterix::core {
class BufferReader;
}

namespace asterix::cat_common {
struct Dsi;
struct TimeOfDay;
} // namespace asterix::cat_common

namespace asterix::cat034 {
struct Cat034ServiceMessageRecord;
enum class MessageType : std::uint8_t;
} // namespace asterix::cat034

namespace asterix::data_items {

[[nodiscard]] bool readI034_000(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_000(cat034::MessageType message_type, std::vector<std::byte> &output);

[[nodiscard]] bool readI034_010(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_010(const cat_common::Dsi &dsi, std::vector<std::byte> &output);

[[nodiscard]] bool readI034_020(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_020(const cat034::SectorNumber &sector_number, std::vector<std::byte> &output);

[[nodiscard]] bool readI034_030(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_030(const cat_common::TimeOfDay &time_of_day, std::vector<std::byte> &output);

[[nodiscard]] bool readI034_041(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_041(const cat034::AntennaRotationPeriod &period, std::vector<std::byte> &output);

[[nodiscard]] bool readI034_050(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_050(const cat034::SystemConfigurationAndStatus &configuration,
                   std::vector<std::byte> &output);

[[nodiscard]] bool readI034_060(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_060(const cat034::SystemProcessingMode &mode, std::vector<std::byte> &output);

[[nodiscard]] bool readI034_070(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_070(const std::vector<cat034::MessageCountValue> &message_count_values,
                   std::vector<std::byte> &output);

[[nodiscard]] bool readI034_090(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_090(const cat034::CollimationError &collimation_error,
                   std::vector<std::byte> &output);

[[nodiscard]] bool readI034_120(core::BufferReader &reader,
                                cat034::Cat034ServiceMessageRecord &record);
void writeI034_120(const cat034::DataSourcePosition &data_source_position,
                   std::vector<std::byte> &output);

} // namespace asterix::data_items

#endif // CAT034_DATA_ITEMS_CAT034DATAITEMS_H
