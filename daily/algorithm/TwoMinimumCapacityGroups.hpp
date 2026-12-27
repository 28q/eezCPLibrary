#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMinimumCapacityGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCapacityGroups.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::array<std::vector<std::size_t>, 2>>
two_minimum_capacity_groups(std::span<const std::uint32_t> a, std::uint64_t x, std::uint64_t y) {
    if (a.size() > 1000000)
        throw std::length_error("team count");
    std::vector<std::size_t> p(a.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    for (auto v : a)
        if (!v)
            throw std::invalid_argument("positive capacity");
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return a[i] > a[j]; });
    std::array<std::uint64_t, 2> goal{x, y};
    for (unsigned first = 0; first < 2; ++first) {
        std::array<std::vector<std::size_t>, 2> g;
        std::size_t at = 0;
        for (auto t : {first, first ^ 1U}) {
            auto lo = at;
            while (at < p.size()) {
                auto i = p[at++];
                if (std::uint64_t(at - lo) * a[i] >= goal[t]) {
                    g[t].assign(p.begin() + lo, p.begin() + at);
                    break;
                }
            }
            if (g[t].empty())
                break;
        }
        if (!g[0].empty() && !g[1].empty())
            return g;
    }
    return std::nullopt;
}
} // namespace eez::daily
