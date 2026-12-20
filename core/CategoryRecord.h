#ifndef CORE_CATEGORY_RECORD_H
#define CORE_CATEGORY_RECORD_H

#include <cstddef>

namespace asterix::core {

enum class AsterixMessageCategory : std::size_t {
    Cat034 = 34,
    Cat048 = 48,
    Cat062 = 62,
    // Add more categories as needed
};


struct CategoryRecord {
    virtual ~CategoryRecord() = default;
    AsterixMessageCategory category;
};

} // namespace asterix::core

#endif // CORE_CATEGORY_RECORD_H