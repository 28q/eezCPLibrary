#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingColorFloorTower.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingColorFloorTower.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t>
alternating_color_floor_tower(std::span<const std::pair<std::uint32_t, std::uint32_t>> floors) {
    auto n = floors.size();
    std::vector<std::size_t> p(n), prev(n, n), len(n);
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto a, auto b) { return floors[a].first > floors[b].first; });
    std::size_t best = n, next = n;
    auto better = [&](auto a, auto b) { return b == n || len[a] > len[b]; };
    for (std::size_t l = 0; l < n;) {
        auto r = l;
        while (r < n && floors[p[r]].first == floors[p[l]].first)
            ++r;
        for (auto j = l; j < r; ++j) {
            auto i = p[j];
            auto parent = best != n && floors[best].second == floors[i].second ? next : best;
            prev[i] = parent;
            len[i] = 1 + (parent == n ? 0 : len[parent]);
        }
        for (auto j = l; j < r; ++j) {
            auto i = p[j];
            if (best != n && floors[i].second == floors[best].second) {
                if (better(i, best))
                    best = i;
            } else if (better(i, best)) {
                next = best;
                best = i;
            } else if (better(i, next))
                next = i;
        }
        l = r;
    }
    std::vector<std::size_t> out;
    for (auto i = best; i != n; i = prev[i])
        out.push_back(i);
    std::reverse(out.begin(), out.end());
    return out;
}
} // namespace eez::daily
