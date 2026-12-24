#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicGestureMatches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGestureMatches.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
namespace cyclic_gesture_win_range_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace cyclic_gesture_win_range_detail
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
cyclic_gesture_win_range(std::span<const std::uint32_t> a, std::span<const std::uint32_t> b) {
    using namespace cyclic_gesture_win_range_detail;

    check(a.size());
    check(b.size());
    if (a.size() != 3 || b.size() != 3)
        return std::nullopt;
    U n = U(a[0]) + a[1] + a[2];
    if (n != U(b[0]) + b[1] + b[2])
        return std::nullopt;
    U low = 0, high = 0;
    for (unsigned i = 0; i < 3; ++i) {
        U target = b[(i + 1) % 3], other = n - target;
        high += std::min<U>(a[i], target);
        if (a[i] > other)
            low = std::max<U>(low, a[i] - other);
    }
    return std::pair{low, high};
}
} // namespace eez::daily
