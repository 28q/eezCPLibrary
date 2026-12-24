#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSkillTeamPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSkillTeamPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_strong_teams_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_strong_teams_detail

inline std::uint64_t maximum_strong_teams(std::span<const std::uint32_t> p,
                                          std::uint64_t threshold) {
    using namespace maximum_strong_teams_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.rbegin(), a.rend());
    U len = 0, teams = 0;
    for (U x : a) {
        ++len;
        if (x * len >= threshold) {
            ++teams;
            len = 0;
        }
    }
    return teams;
}
} // namespace eez::daily
