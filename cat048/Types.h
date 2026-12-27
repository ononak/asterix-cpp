#ifndef CAT048_TYPES_H
#define CAT048_TYPES_H

#include "cat_common/Types.h"

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace asterix {
namespace cat048 {

using Dsi = cat_common::Dsi;

enum class TargetReportType : std::uint8_t {
    NoDetection = 0x00,
    SinglePsrDetection = 0x01,
    SingleSsrDetection = 0x02,
    SsrAndPsrDetection = 0x03,
    SingleModeSAllCall = 0x04,
    SingleModeSRollCall = 0x05,
    ModeSAllCallAndPsr = 0x06,
    ModeSRollCallAndPsr = 0x07
};

enum class Sim : std::uint8_t { RealTarget = 0x00, SimulatedTarget = 0x01 };

enum class Spi : std::uint8_t { NotPresent = 0x00, Present = 0x01 };

enum class Rab : std::uint8_t { TargetTransponder = 0x00, FixedTransponder = 0x01 };

enum class RdpChain : std::uint8_t { Chain1 = 0x00, Chain2 = 0x01 };

enum class TargetReportFriendOrFoe : std::uint8_t {
    NoMode4Interrogation = 0x00,
    FriendlyTarget = 0x01,
    UnknownTarget = 0x02,
    NoReply = 0x03
};

struct TargetReportDescriptorExtension1 {
    bool tst = false;
    bool err = false;
    bool xpp = false;
    bool me = false;
    bool mi = false;
    TargetReportFriendOrFoe foe_fri = TargetReportFriendOrFoe::NoMode4Interrogation;
};

struct TargetReportDescriptorExtension2 {
    std::optional<bool> adsb_information_available;
    std::optional<bool> scn_information_available;
    std::optional<bool> pai_information_available;
};

struct TargetReportDescriptorExtension3 {
    std::optional<std::uint8_t> acas_extended_version_code;
    std::optional<bool> po_transponder_capability_supported;
};

struct TargetReportDescriptorExtension4 {
    std::optional<bool> po_active_for_current_plot;
    std::optional<bool> basic_dataflash_supported;
    std::optional<bool> basic_dataflash_active_for_current_plot;
};

struct TargetReportDescriptorExtension5 {
    std::optional<bool> irm_transponder_capable;
    std::optional<bool> irm_active_for_current_plot;
};

struct TargetReportDescriptor {
    TargetReportType type = TargetReportType::NoDetection;
    Sim sim = Sim::RealTarget;
    RdpChain rdp_chain = RdpChain::Chain1;
    Spi spi = Spi::NotPresent;
    Rab rab = Rab::TargetTransponder;
    std::optional<TargetReportDescriptorExtension1> extension_1;
    std::optional<TargetReportDescriptorExtension2> extension_2;
    std::optional<TargetReportDescriptorExtension3> extension_3;
    std::optional<TargetReportDescriptorExtension4> extension_4;
    std::optional<TargetReportDescriptorExtension5> extension_5;
};

struct WarningErrorConditions {
    std::vector<std::uint8_t> codes;
};

struct MeasuredPositionInPolarCoordinates {
    double rho_m = 0.0;
    double theta_degrees = 0.0;
};

struct CalculatedPositionInCartesianCoordinates {
    double x_m = 0.0;
    double y_m = 0.0;
};

struct Mode2Code {
    std::uint16_t code = 0;
    bool v = false;
    bool g = false;
    bool l = false;
};

struct Mode3ACode {
    std::uint16_t code = 0;
    bool v = false;
    bool g = false;
    bool l = false;
};

struct FlightLevel {
    double flight_level_ft = 0.0;
    bool v = false;
    bool g = false;
};

struct TrackNumber {
    std::uint16_t number = 0;
};

enum class TrackSensor : std::uint8_t { Combined = 0, Psr = 1, SsrOrModeS = 2, Invalid = 3 };

enum class ClimbingDescendingMode : std::uint8_t {
    Maintaining = 0,
    Climbing = 1,
    Descending = 2,
    Unknown = 3
};

struct TrackStatusExtension {
    bool end_of_track = false;
    bool ghost = false;
    bool supplemented = false;
    bool slant_range_correction_and_projection = false;
};

struct TrackStatus {
    bool tentative = false;
    TrackSensor sensor = TrackSensor::Combined;
    bool low_confidence = false;
    bool horizontal_manoeuvre = false;
    ClimbingDescendingMode climbing_descending_mode = ClimbingDescendingMode::Maintaining;
    std::optional<TrackStatusExtension> extension;
};

struct CalculatedTrackVelocityInPolarCoordinates {
    double groundspeed_m_per_s = 0.0;
    double heading_degrees = 0.0;
};

struct TrackQuality {
    double sigma_x_m = 0.0;
    double sigma_y_m = 0.0;
    double sigma_groundspeed_m_per_s = 0.0;
    double sigma_heading_degrees = 0.0;
};

struct AircraftAddress {
    std::uint32_t address = 0;
};

struct AircraftIdentification {
    std::array<char, 8> identification{};
};

} // namespace cat048
} // namespace asterix

#endif // CAT048_TYPES_H