#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsorbableStartingPiles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbableStartingPiles.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace absorb_all_start_indices_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace absorb_all_start_indices_detail

inline std::vector<std::size_t> absorb_all_start_indices(std::span<const std::uint32_t> p) {
    using namespace absorb_all_start_indices_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U sum = 0, barrier = 0;
    for (auto x : a) {
        if (sum < x)
            barrier = x;
        sum += x;
    }
    std::vector<std::size_t> ans;
    for (std::size_t i = 0; i < p.size(); ++i)
        if (p[i] >= barrier)
            ans.push_back(i);
    return ans;
}
} // namespace eez::daily
