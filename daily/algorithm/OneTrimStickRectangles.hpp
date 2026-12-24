#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTrimStickRectangles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTrimStickRectangles.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_trimmed_rectangle_area_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_trimmed_rectangle_area_detail

inline std::uint64_t maximum_trimmed_rectangle_area(std::span<const std::uint32_t> p) {
    using namespace maximum_trimmed_rectangle_area_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.rbegin(), a.rend());
    U prev = 0, total = 0;
    for (std::size_t i = 1; i < a.size();) {
        if (a[i - 1] - a[i] > 1) {
            ++i;
            continue;
        }
        U side = a[i];
        if (!side)
            break;
        if (prev) {
            U v = prev * side;
            if (v > std::numeric_limits<U>::max() - total)
                throw std::overflow_error("rectangle area sum overflow");
            total += v;
            prev = 0;
        } else
            prev = side;
        i += 2;
    }
    return total;
}
} // namespace eez::daily
