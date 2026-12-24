#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagEditTariff.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BagEditTariff.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_multiset_edit_cost_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_multiset_edit_cost_detail
inline std::uint64_t minimum_multiset_edit_cost(std::span<const std::uint32_t> p,
                                                std::span<const std::uint32_t> q, std::uint32_t ins,
                                                std::uint32_t del, std::uint32_t sub) {
    using namespace minimum_multiset_edit_cost_detail;

    check(p.size());
    check(q.size());
    std::map<std::uint32_t, std::int64_t> net;
    for (auto x : p)
        ++net[x];
    for (auto x : q)
        --net[x];
    U u = 0, v = 0;
    for (auto [x, d] : net) {
        (void)x;
        if (d >= 0)
            u += U(d);
        else
            v += U(-d);
    }
    U paired = std::min(u, v), a = paired * std::min<U>(sub, U(ins) + del),
      b = (u - paired) * del + (v - paired) * ins;
    if (a > std::numeric_limits<U>::max() - b)
        throw std::overflow_error("edit cost overflow");
    return a + b;
}
} // namespace eez::daily
