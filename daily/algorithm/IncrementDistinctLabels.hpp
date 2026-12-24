#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementDistinctLabels.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementDistinctLabels.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace distinct_label_increment_cost_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace distinct_label_increment_cost_detail

inline std::uint64_t distinct_label_increment_cost(std::span<const std::uint32_t> p) {
    using namespace distinct_label_increment_cost_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U next = 0, cost = 0;
    for (U x : a) {
        U y = std::max(x, next);
        cost += y - x;
        next = y + 1;
    }
    return cost;
}
} // namespace eez::daily
