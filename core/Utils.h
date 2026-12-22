#ifndef CORE_UTILS_H
#define CORE_UTILS_H

#include <bit>
#include <span>
#include <type_traits>

namespace asterix {
namespace core {

template <typename T>
concept UnsignedIntegralType = std::is_integral_v<T> && std::is_unsigned_v<T>;

template <UnsignedIntegralType T> inline T extractBits(T value, T mask) {
    return static_cast<T>((value & mask) >> std::countr_zero(mask));
}

} // namespace core

template <typename TRecord, typename TFieldValue> struct DataItemField {
    using Setter = void (*)(TRecord &, TFieldValue);
    TFieldValue mask;
    Setter setter;
};

template <typename TRecord, typename TFieldValue>
void setCategoryField(std::span<const DataItemField<TRecord, TFieldValue>> setters, TRecord &record,
                      TFieldValue value) {
    for (auto &field : setters) {
        if (field.setter) {
            const auto v = core::extractBits(value, field.mask);
            field.setter(record, v);
        }
    }
}
} // namespace asterix

#endif // CORE_UTILS_H