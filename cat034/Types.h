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

using SectorNumber = double;
using AntennaRotationPeriod = double;

struct CommonSystemConfiguration {
    bool nogo = false;
    bool rdpc = false;
    bool rdpr = false;
    bool ovl_rdp = false;
    bool ovl_xmt = false;
    bool msc = false;
    bool tsv = false;
};

enum class PsrChannelSelection : std::uint8_t {
    None = 0,
    ChannelA = 1,
    ChannelB = 2,
    Diversity = 3
};

enum class SsrModeSChannelSelection : std::uint8_t {
    None = 0,
    ChannelA = 1,
    ChannelB = 2,
    Invalid = 3
};

struct PsrSystemConfiguration {
    bool ant = false;
    PsrChannelSelection ch_a_b = PsrChannelSelection::None;
    bool ovl = false;
    bool msc = false;
};

struct SsrSystemConfiguration {
    bool ant = false;
    SsrModeSChannelSelection ch_a_b = SsrModeSChannelSelection::None;
    bool ovl = false;
    bool msc = false;
};

struct ModeSSystemConfiguration {
    bool ant = false;
    SsrModeSChannelSelection ch_a_b = SsrModeSChannelSelection::None;
    bool ovl_sur = false;
    bool msc = false;
    bool scf = false;
    bool dlf = false;
    bool ovl_scf = false;
    bool ovl_dlf = false;
};

struct SystemConfigurationAndStatus {
    std::optional<CommonSystemConfiguration> com;
    std::optional<PsrSystemConfiguration> psr;
    std::optional<SsrSystemConfiguration> ssr;
    std::optional<ModeSSystemConfiguration> mds;
};

enum class ReductionStep : std::uint8_t {
    None = 0,
    Step1 = 1,
    Step2 = 2,
    Step3 = 3,
    Step4 = 4,
    Step5 = 5,
    Step6 = 6,
    Step7 = 7
};

struct CommonSystemProcessingMode {
    ReductionStep red_rdp = ReductionStep::None;
    ReductionStep red_xmt = ReductionStep::None;
};

enum class StcMap : std::uint8_t { Map1 = 0, Map2 = 1, Map3 = 2, Map4 = 3 };

struct PsrSystemProcessingMode {
    bool pol = false;
    ReductionStep red_rad = ReductionStep::None;
    StcMap stc = StcMap::Map1;
};

struct SsrSystemProcessingMode {
    ReductionStep red_rad = ReductionStep::None;
};

struct ModeSSystemProcessingMode {
    ReductionStep red_rad = ReductionStep::None;
    bool clu = false;
};

struct SystemProcessingMode {
    std::optional<CommonSystemProcessingMode> com;
    std::optional<PsrSystemProcessingMode> psr;
    std::optional<SsrSystemProcessingMode> ssr;
    std::optional<ModeSSystemProcessingMode> mds;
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
