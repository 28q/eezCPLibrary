#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClassSuccessAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ClassSuccessAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace optimal_success_additions_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace optimal_success_additions_detail
inline std::vector<std::uint32_t> optimal_success_additions(std::span<const std::uint32_t> p,
                                                            std::span<const std::uint32_t> t,
                                                            std::uint32_t extra) {
    using namespace optimal_success_additions_detail;

    check(p.size());
    check(t.size());
    if (p.size() != t.size() || (p.empty() && extra))
        throw std::invalid_argument("invalid class list");
    std::vector<std::size_t> q;
    std::vector<std::uint32_t> add(p.size());
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (!t[i] || p[i] > t[i])
            throw std::invalid_argument("invalid class ratio");
        if (U(t[i]) + extra > 1000000)
            throw std::length_error("ratio comparison bound");
        q.push_back(i);
    }
    auto cmp = [&](auto a, auto b) {
        U x = U(t[a]) + add[a], y = U(t[b]) + add[b], l = (t[a] - p[a]) * y * (y + 1),
          r = (t[b] - p[b]) * x * (x + 1);
        return l != r ? l < r : a > b;
    };
    std::make_heap(q.begin(), q.end(), cmp);
    while (extra--) {
        std::pop_heap(q.begin(), q.end(), cmp);
        ++add[q.back()];
        std::push_heap(q.begin(), q.end(), cmp);
    }
    return add;
}
} // namespace eez::daily
