#ifndef CAT048_TYPES_H
#define CAT048_TYPES_H

#include "model/Types.h"

#include <cstdint>
#include <optional>

namespace asterix {
namespace cat048 {

using DataSourceIdentifier = model::DataSourceIdentifier;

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

enum class RdpChain : std::uint8_t { Chain1 = 0x00, Chain2 = 0x01 };

enum class TargetReportFriendOrFoe : std::uint8_t {
    NoMode4Interrogation = 0x00,
    FriendlyTarget = 0x01,
    UnknownTarget = 0x02,
    NoReply = 0x03
};

enum class AcasExtendedVersion : std::uint8_t {
    NonExtended = 0x00,
    XaVersion1 = 0x01,
    XuVersion1 = 0x02
};

struct TargetReportDescriptorExtension1 {
    bool test_target = false;
    bool extended_range_detection = false;
    bool x_pulse_present = false;
    bool military_emergency = false;
    bool military_identification = false;
    TargetReportFriendOrFoe foe_fri = TargetReportFriendOrFoe::NoMode4Interrogation;
};

struct TargetReportDescriptorExtension2 {
    std::optional<bool> adsb_information_available;
    std::optional<bool> scn_information_available;
    std::optional<bool> pai_information_available;
};

struct TargetReportDescriptorExtension3 {
    std::optional<AcasExtendedVersion> acas_extended_version;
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
    bool simulated = false;
    RdpChain rdp_chain = RdpChain::Chain1;
    bool spi = false;
    bool report_from_fixed_transponder = false;
    std::optional<TargetReportDescriptorExtension1> extension_1;
    std::optional<TargetReportDescriptorExtension2> extension_2;
    std::optional<TargetReportDescriptorExtension3> extension_3;
    std::optional<TargetReportDescriptorExtension4> extension_4;
    std::optional<TargetReportDescriptorExtension5> extension_5;
};

} // namespace cat048
} // namespace asterix

#endif // CAT048_TYPES_H