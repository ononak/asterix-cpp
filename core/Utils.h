#ifndef CORE_UTILS_H
#define CORE_UTILS_H

#include <bit>
#include <span>
#include <stdexcept>
#include <type_traits>

namespace asterix {
namespace core {

template <typename T>
concept UnsignedIntegralType = std::is_integral_v<T> && std::is_unsigned_v<T>;

template <UnsignedIntegralType T> inline T extractBits(T value, T mask) {
    return static_cast<T>((value & mask) >> std::countr_zero(mask));
}

} // namespace core

template <typename TRecord, typename TFieldValue> struct DataItemSetter {
    using Setter = void (*)(TRecord &, TFieldValue);
    TFieldValue mask;
    Setter setter;
};

template <typename TRecord, typename TFieldValue>
void setCategoryField(std::span<const DataItemSetter<TRecord, TFieldValue>> setters,
                      TRecord &record, TFieldValue value) {
    for (auto &field : setters) {
        if (field.setter) {
            const auto v = core::extractBits(value, field.mask);
            field.setter(record, v);
        }
    }
}

template <typename TRecord, core::UnsignedIntegralType TFieldValue>
    requires(!std::is_same_v<TFieldValue, bool>)
struct DataItemGetter {
    using Getter = TFieldValue (*)(const TRecord &);
    TFieldValue mask;
    Getter getter;
};

// Combine fields using contiguous masks.
template <typename TRecord, core::UnsignedIntegralType TFieldValue>
    requires(!std::is_same_v<TFieldValue, bool>)
[[nodiscard]] TFieldValue
getCategoryField(std::span<const DataItemGetter<TRecord, TFieldValue>> getters,
                 const TRecord &record) {
    TFieldValue result = 0;
    // Bits used so far.
    TFieldValue used_mask = 0;
    for (const auto &field : getters) {
        if (!field.getter) {
            continue;
        }
        if (field.mask == 0 || (used_mask & field.mask) != 0) {
            throw std::invalid_argument("Invalid or overlapping data item field mask");
        }
        // Find the maximum field value.
        const auto shift = std::countr_zero(field.mask);
        const auto max_value = static_cast<TFieldValue>(field.mask >> shift);
        const auto value = field.getter(record);
        if (value > max_value) {
            throw std::out_of_range("Data item field value does not fit its mask");
        }
        result = static_cast<TFieldValue>(result | (value << shift));
        used_mask = static_cast<TFieldValue>(used_mask | field.mask);
    }
    return result;
}
} // namespace asterix

#endif // CORE_UTILS_H