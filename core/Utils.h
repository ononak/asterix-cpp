#ifndef CORE_UTILS_H
#define CORE_UTILS_H

#include "core/AsterixProtocol.h"

#include <array>
#include <bit>
#include <cstddef>
#include <ranges>
#include <stdexcept>
#include <type_traits>

namespace asterix::core {

template <typename T>
concept UnsignedIntegralType = std::is_integral_v<T> && std::is_unsigned_v<T>;

template <UnsignedIntegralType T> inline T extractBits(T value, T mask) {
    return static_cast<T>((value & mask) >> std::countr_zero(mask));
}

template <UnsignedIntegralType T> inline std::array<std::byte, sizeof(T)> asBytes(T value) {
    auto input_data_size = sizeof(T);
    std::array<std::byte, sizeof(T)> output = {};
    for (std::size_t i = 0; i < input_data_size; ++i) {
        output[i] = static_cast<std::byte>(
            (value >> ((input_data_size - i - 1) * core::kOctetBits)) & core::kOctetMask);
    }
    return output;
}

template <typename TRecord, UnsignedIntegralType TFieldValue> struct DataItemSetter {
    using Setter = void (*)(TRecord &, TFieldValue);
    TFieldValue mask;
    Setter setter;
};

template <std::ranges::input_range TSetters, typename TRecord, typename TFieldValue>
void setCategoryField(const TSetters &setters, TRecord &record, TFieldValue value) {
    for (const auto &field : setters) {
        if (field.setter) {
            const auto field_value = extractBits(value, field.mask);
            field.setter(record, field_value);
        }
    }
}

template <typename TRecord, UnsignedIntegralType TFieldValue>
    requires(!std::is_same_v<TFieldValue, bool>)
struct DataItemGetter {
    using Getter = TFieldValue (*)(const TRecord &);
    TFieldValue mask;
    Getter getter;
};

// Combine fields using contiguous masks.
template <UnsignedIntegralType TFieldValue, std::ranges::input_range TGetters, typename TRecord>
    requires(!std::is_same_v<TFieldValue, bool>)
[[nodiscard]] TFieldValue getCategoryField(const TGetters &getters, const TRecord &record) {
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
        const auto value = static_cast<TFieldValue>(field.getter(record) & max_value);
        result = static_cast<TFieldValue>(result | (value << shift));
        used_mask = static_cast<TFieldValue>(used_mask | field.mask);
    }
    return result;
}
} // namespace asterix::core

#endif // CORE_UTILS_H
