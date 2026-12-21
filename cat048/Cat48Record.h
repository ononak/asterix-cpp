#ifndef CAT048_CAT48RECORD_H
#define CAT048_CAT48RECORD_H

#include "cat048/Types.h"
#include "core/CategoryRecord.h"

namespace asterix {
namespace cat048 {

struct Cat48Record : public asterix::core::CategoryRecord {
    Cat48Record() { category = asterix::core::AsterixMessageCategory::Cat048; }
    DataSourceIdentifier dsi;
    TargetReportDescriptor target_report_descriptor;
};

} // namespace cat048
} // namespace asterix

#endif // CAT048_CAT48RECORD_H