#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeIngredientApproval.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeIngredientApproval.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <set>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct ThreeIngredientMix {
    std::size_t accepted;
    std::array<std::uint32_t, 3> amounts;
};
inline ThreeIngredientMix three_ingredient_approval(std::uint32_t budget,
                                                    std::span<const std::array<std::uint32_t, 3>> req) {
    using U = std::uint64_t;
    std::set<std::uint32_t> first{0};
    for (auto a : req)
        if (U(a[0]) + a[1] + a[2] <= budget)
            first.insert(a[0]);
    ThreeIngredientMix best{0, {0, 0, budget}};
    for (auto x : first) {
        std::vector<std::pair<U, int>> ev;
        for (auto a : req)
            if (a[0] <= x && U(x) + a[1] + a[2] <= budget) {
                ev.emplace_back(a[1], 1);
                ev.emplace_back(U(budget) - x - a[2] + 1, -1);
            }
        std::sort(ev.begin(), ev.end());
        std::int64_t live = 0;
        for (std::size_t i = 0; i < ev.size();) {
            auto y = ev[i].first;
            do {
                live += ev[i++].second;
            } while (i < ev.size() && ev[i].first == y);
            if (static_cast<std::size_t>(live) > best.accepted)
                best = {static_cast<std::size_t>(live),
                        {x, static_cast<std::uint32_t>(y), static_cast<std::uint32_t>(budget - x - y)}};
        }
    }
    return best;
}
} // namespace eez::daily
