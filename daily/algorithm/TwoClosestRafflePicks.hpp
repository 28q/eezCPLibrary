#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoClosestRafflePicks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoClosestRafflePicks.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RaffleTwoPickPlan {
    std::uint32_t covered, first, second;
};
inline RaffleTwoPickPlan two_closest_raffle_picks(std::uint32_t k, std::vector<std::uint32_t> s) {
    if (!k || k > 1000000000)
        throw std::invalid_argument("raffle domain");
    for (auto x : s)
        if (!x || x > k)
            throw std::out_of_range("sold pick");
    if (s.empty())
        return {k, 1, 1};
    std::sort(s.begin(), s.end());
    s.erase(std::unique(s.begin(), s.end()), s.end());
    RaffleTwoPickPlan best{0, 1, 1};
    using P = std::pair<std::uint32_t, std::uint32_t>;
    P a{0, 1}, b{0, 1};
    auto gap = [&](std::uint32_t g, std::uint32_t p, std::uint32_t q, bool inner) {
        if (!g)
            return;
        P z{inner ? (g + 1) / 2 : g, p};
        if (z > a) {
            b = a;
            a = z;
        } else if (z > b)
            b = z;
        if (g > best.covered)
            best = {g, p, q};
    };
    gap(s[0] - 1, s[0] > 1 ? s[0] - 1 : 1, 1, false);
    for (std::size_t i = 1; i < s.size(); ++i)
        gap(s[i] - s[i - 1] - 1, s[i - 1] + 1, s[i] - 1, true);
    gap(k - s.back(), s.back() < k ? s.back() + 1 : k, k, false);
    if (a.first + b.first > best.covered)
        best = {a.first + b.first, a.second, b.second};
    return best;
}
} // namespace eez::daily
