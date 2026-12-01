#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

namespace detail {

inline constexpr std::ptrdiff_t kShellDivisor = 3;
inline constexpr std::ptrdiff_t kShellIncrement = 1;
inline constexpr std::size_t kRadixBits = 8;
inline constexpr std::size_t kRadixBuckets = std::size_t{1} << kRadixBits;
inline constexpr std::uint64_t kRadixMask = kRadixBuckets - 1;

/// Начальный шаг последовательности Кнута: 1, 4, 13, 40, ... (наибольший, меньший n / 3).
template <typename Difference>
Difference initial_shell_gap(Difference size) {
    Difference gap = 1;
    while (gap < size / kShellDivisor) {
        gap = gap * kShellDivisor + kShellIncrement;
    }
    return gap;
}

/// Сортировка вставками с заданным шагом (один проход сортировки Шелла).
template <typename RandomIt, typename Compare>
void gapped_insertion_sort(RandomIt first, std::ptrdiff_t size, std::ptrdiff_t gap, Compare comp) {
    using Value = typename std::iterator_traits<RandomIt>::value_type;
    for (std::ptrdiff_t i = gap; i < size; ++i) {
        Value current = std::move(first[i]);
        std::ptrdiff_t j = i;
        for (; j >= gap && comp(current, first[j - gap]); j -= gap) {
            first[j] = std::move(first[j - gap]);
        }
        first[j] = std::move(current);
    }
}

/// Приводит целый ключ к беззнаковому так, чтобы порядок сохранялся (знаковый бит инвертируется).
template <typename Key>
std::make_unsigned_t<Key> order_preserving_key(Key key) {
    using Unsigned = std::make_unsigned_t<Key>;
    constexpr Unsigned kSignBit = static_cast<Unsigned>(Unsigned{1} << (std::numeric_limits<Unsigned>::digits - 1));
    const auto bits = static_cast<Unsigned>(key);
    return std::is_signed<Key>::value ? static_cast<Unsigned>(bits ^ kSignBit) : bits;
}

/// Один устойчивый проход подсчёта по одному «разряду» (байту) ключа.
template <typename RandomIt, typename Value, typename ByteOf>
void radix_pass(RandomIt first, std::size_t size, std::vector<Value>& buffer, ByteOf byte_of) {
    std::vector<std::size_t> offsets(kRadixBuckets + 1, 0);
    for (std::size_t i = 0; i < size; ++i) {
        ++offsets[byte_of(first[i]) + 1];
    }
    std::partial_sum(offsets.begin(), offsets.end(), offsets.begin());
    for (std::size_t i = 0; i < size; ++i) {
        const std::size_t bucket = byte_of(first[i]);
        buffer[offsets[bucket]++] = std::move(first[i]);
    }
    std::move(buffer.begin(), buffer.end(), first);
}

}  // namespace detail

/// Ключ по умолчанию для поразрядной сортировки: сам элемент (должен быть целым числом).
struct IdentityKey {
    template <typename T>
    constexpr const T& operator()(const T& value) const {
        return value;
    }
};

/**
 * @brief Сортировка Шелла (шаги Кнута) для диапазона итераторов с произвольным доступом.
 * @tparam RandomIt итератор с произвольным доступом (указатель, vector, deque, массив)
 * @tparam Compare функтор сравнения «меньше» (по умолчанию std::less<>)
 * @param first начало диапазона
 * @param last конец диапазона
 * @param comp сравнение
 */
template <typename RandomIt, typename Compare = std::less<>>
void shell_sort(RandomIt first, RandomIt last, Compare comp = Compare()) {
    const std::ptrdiff_t size = last - first;
    for (std::ptrdiff_t gap = detail::initial_shell_gap(size); gap > 0; gap = (gap - 1) / detail::kShellDivisor) {
        detail::gapped_insertion_sort(first, size, gap, comp);
    }
}

/// Сортировка Шелла для контейнера (std::vector, std::deque, std::array) или встроенного массива.
template <typename Container, typename Compare = std::less<>,
          typename = decltype(std::begin(std::declval<Container&>()))>
void shell_sort(Container& container, Compare comp = Compare()) {
    shell_sort(std::begin(container), std::end(container), comp);
}

/**
 * @brief Поразрядная сортировка LSD (от младшего разряда к старшему), устойчивая.
 * @tparam RandomIt итератор с произвольным доступом
 * @tparam KeyFn функтор, возвращающий целый ключ элемента (по умолчанию сам элемент)
 * @details Для каждого байта ключа выполняется устойчивый проход подсчёта; знаковые ключи поддерживаются.
 */
template <typename RandomIt, typename KeyFn = IdentityKey>
void lsd_radix_sort(RandomIt first, RandomIt last, KeyFn key = KeyFn()) {
    using Value = typename std::iterator_traits<RandomIt>::value_type;
    using Key = std::decay_t<decltype(key(*first))>;
    static_assert(std::is_integral<Key>::value && !std::is_same<Key, bool>::value,
                  "ключ поразрядной сортировки должен быть целым числом");
    const auto size = static_cast<std::size_t>(last - first);
    if (size < 2) {
        return;
    }
    std::vector<Value> buffer(first, last);
    for (std::size_t pass = 0; pass < sizeof(Key); ++pass) {
        auto byte_of = [&key, pass](const Value& element) {
            const auto ordered = static_cast<std::uint64_t>(detail::order_preserving_key<Key>(key(element)));
            return static_cast<std::size_t>((ordered >> (detail::kRadixBits * pass)) & detail::kRadixMask);
        };
        detail::radix_pass(first, size, buffer, byte_of);
    }
}

/// Поразрядная LSD-сортировка для контейнера или встроенного массива.
template <typename Container, typename KeyFn = IdentityKey, typename = decltype(std::begin(std::declval<Container&>()))>
void lsd_radix_sort(Container& container, KeyFn key = KeyFn()) {
    lsd_radix_sort(std::begin(container), std::end(container), key);
}

}  // namespace lab4
