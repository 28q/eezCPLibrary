#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortionCutting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PortionCutting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace maximum_equal_portion_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_equal_portion_detail
inline std::uint64_t maximum_equal_portion(std::span<const std::uint32_t> a, std::uint64_t k) {
    using namespace maximum_equal_portion_detail;

    check(a.size());
    if (!k)
        throw std::invalid_argument("positive group count required");
    if (a.empty())
        return 0;
    U lo = 0, hi = U(*std::max_element(a.begin(), a.end())) + 1;
    while (lo + 1 < hi) {
        U m = (lo + hi) / 2, s = 0;
        for (auto x : a)
            s += x / m;
        if (s >= k)
            lo = m;
        else
            hi = m;
    }
    return lo;
}
} // namespace eez::daily
