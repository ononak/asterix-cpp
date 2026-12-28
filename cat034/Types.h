#ifndef CAT034_TYPES_H
#define CAT034_TYPES_H

#include "cat_common/Types.h"

#include <cstdint>
#include <optional>

namespace asterix::cat034 {

using Dsi = cat_common::Dsi;

enum class MessageType : std::uint8_t {
    NorthMarker = 1,
    SectorCrossing = 2,
    GeographicalFiltering = 3,
    JammingStrobe = 4,
    SolarStorm = 5,
    SsrJammingStrobe = 6,
    ModeSJammingStrobe = 7
};

struct SectorNumber {
    double azimuth_degrees = 0.0;
};

struct AntennaRotationPeriod {
    double period_seconds = 0.0;
};

struct CommonSystemConfiguration {
    bool system_inhibited = false;
    bool rdpc_2_selected = false;
    bool rdpc_reset = false;
    bool rdp_overloaded = false;
    bool transmission_overloaded = false;
    bool monitoring_system_disconnected = false;
    bool time_source_invalid = false;
};

struct PsrSystemConfiguration {
    bool antenna_2_selected = false;
    std::uint8_t channel_selection = 0;
    bool overloaded = false;
    bool monitoring_system_disconnected = false;
};

struct SsrSystemConfiguration {
    bool antenna_2_selected = false;
    std::uint8_t channel_selection = 0;
    bool overloaded = false;
    bool monitoring_system_disconnected = false;
};

struct ModeSSystemConfiguration {
    bool antenna_2_selected = false;
    std::uint8_t channel_selection = 0;
    bool surveillance_overloaded = false;
    bool monitoring_system_disconnected = false;
    bool surveillance_coordination_channel_b_selected = false;
    bool data_link_channel_b_selected = false;
    bool surveillance_coordination_overloaded = false;
    bool data_link_overloaded = false;
};

struct SystemConfigurationAndStatus {
    std::optional<CommonSystemConfiguration> common;
    std::optional<PsrSystemConfiguration> psr;
    std::optional<SsrSystemConfiguration> ssr;
    std::optional<ModeSSystemConfiguration> mode_s;
};

struct CommonSystemProcessingMode {
    std::uint8_t rdp_reduction_steps = 0;
    std::uint8_t transmission_reduction_steps = 0;
};

struct PsrSystemProcessingMode {
    bool circular_polarization = false;
    std::uint8_t reduction_steps = 0;
    std::uint8_t stc_map = 0;
};

struct SsrSystemProcessingMode {
    std::uint8_t reduction_steps = 0;
};

struct ModeSSystemProcessingMode {
    std::uint8_t reduction_steps = 0;
    bool non_autonomous = false;
};

struct SystemProcessingMode {
    std::optional<CommonSystemProcessingMode> common;
    std::optional<PsrSystemProcessingMode> psr;
    std::optional<SsrSystemProcessingMode> ssr;
    std::optional<ModeSSystemProcessingMode> mode_s;
};

enum class MessageCounterType : std::uint8_t {
    NoDetection = 0,
    SinglePsrTargetReports = 1,
    SingleSsrTargetReports = 2,
    SsrAndPsrTargetReports = 3,
    SingleAllCallTargetReports = 4,
    SingleRollCallTargetReports = 5,
    AllCallAndPsrTargetReports = 6,
    RollCallAndPsrTargetReports = 7,
    WeatherDataFilter = 8,
    JammingStrobeFilter = 9,
    PsrDataFilter = 10,
    SsrModeSDataFilter = 11,
    SsrModeSAndPsrDataFilter = 12,
    EnhancedSurveillanceDataFilter = 13,
    PsrAndEnhancedSurveillanceFilter = 14,
    PsrEnhancedSurveillanceAndSsrModeSOutsideAreaFilter = 15,
    PsrEnhancedSurveillanceAndAllSsrModeSFilter = 16,
    ReinterrogationsPerSector = 17,
    BdsSwapAndWrongDfRepliesPerSector = 18,
    ModeACFruitPerSector = 19,
    ModeSFruitPerSector = 20
};

struct MessageCountValue {
    MessageCounterType type = MessageCounterType::NoDetection;
    std::uint16_t count = 0;
};

struct CollimationError {
    double range_error_m = 0.0;
    double azimuth_error_degrees = 0.0;
};

struct DataSourcePosition {
    double height_m = 0.0;
    double latitude_degrees = 0.0;
    double longitude_degrees = 0.0;
};

} // namespace asterix::cat034

#endif // CAT034_TYPES_H
