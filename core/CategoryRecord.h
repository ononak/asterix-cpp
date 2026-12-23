#ifndef CORE_CATEGORY_RECORD_H
#define CORE_CATEGORY_RECORD_H

#include "core/AsterixProtocol.h"

namespace asterix::core {

struct CategoryRecord {
    virtual ~CategoryRecord() = default;
    AsterixMessageCategory category;
};

} // namespace asterix::core

#endif // CORE_CATEGORY_RECORD_H