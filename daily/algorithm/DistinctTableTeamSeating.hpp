#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctTableTeamSeating.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTableTeamSeating.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::vector<std::size_t>>>
distinct_table_team_seating(std::span<const unsigned> teams, std::span<const unsigned> tables) {
    using P = std::pair<unsigned, std::size_t>;
    if (teams.size() > 1000000 || tables.size() > 1000000)
        throw std::length_error("dimension");
    std::uint64_t all = 0;
    for (auto n : teams)
        all += n;
    if (all > 1000000)
        throw std::length_error("guest count");
    std::priority_queue<P> q;
    for (std::size_t j = 0; j < tables.size(); ++j)
        if (tables[j])
            q.emplace(tables[j], j);
    std::vector<std::vector<std::size_t>> ans;
    for (auto n : teams) {
        if (q.size() < n)
            return std::nullopt;
        std::vector<P> back;
        auto &row = ans.emplace_back();
        for (unsigned k = 0; k < n; ++k) {
            auto [c, j] = q.top();
            q.pop();
            row.push_back(j);
            if (c > 1)
                back.emplace_back(c - 1, j);
        }
        for (auto x : back)
            q.push(x);
    }
    return ans;
}
} // namespace eez::daily
