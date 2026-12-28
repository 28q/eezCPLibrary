#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerrainLevelRelocationCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainLevelRelocationCost.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint32_t>
terrain_level_relocation_cost(std::span<const std::uint32_t> a, std::uint32_t buy, std::uint32_t drop,
                              std::uint32_t transfer) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::invalid_argument("size or costs");
    if (a.empty())
        return {0, 0};
    auto lo = *std::min_element(a.begin(), a.end()), hi = *std::max_element(a.begin(), a.end());
    U volume = U(hi - lo) * a.size(), bound = std::max(buy, drop);
    if (bound && volume > std::numeric_limits<U>::max() / bound)
        throw std::overflow_error("cost bound");
    auto unit = std::min<U>(transfer, U(buy) + drop);
    auto cost = [&](auto h) {
        U d = 0, s = 0;
        for (auto v : a) {
            if (v < h)
                d += h - v;
            else
                s += v - h;
        }
        auto t = std::min(d, s);
        return t * unit + (d - t) * buy + (s - t) * drop;
    };
    while (lo < hi) {
        auto m = lo + (hi - lo) / 2;
        if (cost(m) <= cost(m + 1))
            hi = m;
        else
            lo = m + 1;
    }
    return {cost(lo), lo};
}
} // namespace eez::daily
