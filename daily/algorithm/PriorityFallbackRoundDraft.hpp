#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityFallbackRoundDraft.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityFallbackRoundDraft.hpp.html
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::vector<std::size_t>>
priority_fallback_round_draft(std::size_t players, const std::vector<std::vector<std::size_t>> &preferences,
                              std::size_t rounds) {
    auto n = preferences.size();
    if (n && rounds > players / n)
        throw std::invalid_argument("insufficient players");
    for (const auto &v : preferences)
        for (auto p : v)
            if (p >= players)
                throw std::out_of_range("draft id");
    std::vector<std::vector<std::size_t>> z(n);
    if (!n || !rounds)
        return z;
    std::vector<bool> taken(players);
    std::vector<std::size_t> pos(n);
    std::size_t pub = 0;
    for (std::size_t r = 0; r < rounds; ++r)
        for (std::size_t i = 0; i < n; ++i) {
            const auto &v = preferences[i];
            auto &j = pos[i];
            while (j < v.size() && taken[v[j]])
                ++j;
            std::size_t pick;
            if (j < v.size())
                pick = v[j++];
            else {
                while (taken[pub])
                    ++pub;
                pick = pub++;
            }
            taken[pick] = true;
            z[i].push_back(pick);
        }
    return z;
}
} // namespace eez::daily
