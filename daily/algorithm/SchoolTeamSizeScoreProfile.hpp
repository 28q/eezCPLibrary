#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SchoolTeamSizeScoreProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SchoolTeamSizeScoreProfile.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t>
school_team_size_score_profile(std::span<const std::pair<int, std::uint32_t>> a) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("students");
    std::map<int, std::vector<U>> g;
    for (auto [s, v] : a)
        g[s].push_back(v);
    std::vector<U> z(a.size());
    for (auto &row : g) {
        auto &v = row.second;
        std::sort(v.begin(), v.end(), std::greater<>());
        std::partial_sum(v.begin(), v.end(), v.begin());
        for (std::size_t k = 1; k <= v.size(); ++k)
            z[k - 1] += v[v.size() / k * k - 1];
    }
    return z;
}
} // namespace eez::daily
