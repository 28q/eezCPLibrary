#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CaptainBoostedTeams.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CaptainBoostedTeams.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <vector>

namespace eez::daily {
inline std::vector<std::vector<std::size_t>> captain_boosted_teams(std::span<const std::uint32_t> strength,
                                                                   std::uint64_t threshold) {
    std::vector<std::size_t> p(strength.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return strength[i] > strength[j]; });
    std::vector<std::vector<std::size_t>> z;
    std::size_t l = 0, r = p.size();
    while (l < r) {
        auto a = strength[p[l]];
        if (!a || threshold / a >= r - l)
            break;
        auto extra = threshold / a;
        auto &v = z.emplace_back();
        v.push_back(p[l++]);
        while (extra--)
            v.push_back(p[--r]);
    }
    return z;
}
} // namespace eez::daily
