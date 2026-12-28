#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominatedSkillRoster.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedSkillRoster.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::vector<std::size_t>>
dominated_skill_roster(std::span<const std::pair<std::uint64_t, std::uint32_t>> a) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("roster");
    std::map<U, unsigned> f;
    for (auto i : a)
        ++f[i.first];
    std::vector<U> d;
    for (auto [x, k] : f)
        if (k > 1)
            d.push_back(x);
    U score = 0;
    std::vector<std::size_t> z;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (std::any_of(d.begin(), d.end(), [&](auto m) { return !(a[i].first & ~m); })) {
            z.push_back(i);
            score += a[i].second;
        }
    return {score, std::move(z)};
}
} // namespace eez::daily
