#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncumbentStreakChampion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncumbentStreakChampion.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::pair<std::size_t, std::uint64_t> incumbent_streak_champion(std::span<const std::int64_t> a,
                                                                       std::uint64_t k) {
    if (a.size() < 2 || a.size() > 1000000 || !k || k > 1000000000000000000ULL)
        throw std::invalid_argument("match size");
    std::size_t who = 0;
    std::uint64_t s = 0;
    for (std::size_t i = 1; i < a.size(); ++i) {
        if (a[i] > a[who]) {
            who = i;
            s = 0;
        }
        if (++s == k)
            return {who, i};
    }
    return {who, a.size() - 1 + k - s};
}
} // namespace eez::daily
