#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointMexAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointMexAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_group_mex_sum_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_group_mex_sum_detail

inline std::uint64_t maximum_group_mex_sum(std::span<const std::uint32_t> p, std::uint32_t k) {
    using namespace maximum_group_mex_sum_detail;
    check(p.size());
    std::vector<std::uint32_t> f(p.size());
    for (auto x : p)
        if (x < p.size())
            ++f[x];
    U ans = 0, on = k;
    for (auto c : f) {
        on = std::min<U>(on, c);
        ans += on;
        if (!on)
            break;
    }
    return ans;
}
} // namespace eez::daily
