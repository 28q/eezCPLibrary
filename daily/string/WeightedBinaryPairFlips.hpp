#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedBinaryPairFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WeightedBinaryPairFlips.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
enum class BinaryPairFlipKind { arbitrary_pair, adjacent_walk };
struct BinaryPairFlipBlock {
    BinaryPairFlipKind kind;
    std::size_t left, right; // endpoints inclusive, left < right
};
struct WeightedBinaryPairFlipPlan {
    std::uint64_t cost;
    std::size_t operations; // actual number of elementary flips, not the optimized quantity
    std::vector<BinaryPairFlipBlock> blocks;
};
namespace weighted_binary_pair_flip_detail {
using Cost = std::optional<std::uint64_t>; // inside the DP, nullopt represents an exceeded price
inline Cost extend(Cost a, std::size_t d, std::uint64_t unit) {
    if (!a || (unit != 0 && d > (std::numeric_limits<std::uint64_t>::max() - *a) / unit))
        return std::nullopt;
    return *a + static_cast<std::uint64_t>(d) * unit;
}
template<class Trace>
inline Cost solve(std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t y, Trace trace) {
    if (p.size() != q.size()) return std::nullopt;
    Cost prev = 0, prev2;
    std::size_t m = 0, last = 0;
    for (std::size_t i = 0; i < p.size(); ++i) {
        if ((p[i] != '0' && p[i] != '1') || (q[i] != '0' && q[i] != '1')) return std::nullopt;
        if (p[i] == q[i]) continue;
        ++m;
        // Endpoints left for arbitrary pairs have the same parity as m.
        // Charge the pair only on its second endpoint: no doubled prices.
        auto unpaired = extend(prev, m % 2 == 0, x);
        auto walk = extend(prev2, i - last, y);
        const bool take_walk = walk && (!unpaired || *walk < *unpaired);
        trace(i, take_walk);
        prev2 = prev;
        prev = take_walk ? walk : unpaired;
        last = i;
    }
    if (m % 2) return std::nullopt;
    if (!prev) throw std::overflow_error("minimum binary pair flip cost exceeds uint64_t");
    return prev;
}
} // namespace weighted_binary_pair_flip_detail

// Flip ANY two distinct bits in p at price x. Neighbors may alternatively be flipped at price y.
inline std::optional<std::uint64_t> weighted_binary_pair_flip_cost(
        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t y) {
    return weighted_binary_pair_flip_detail::solve(p, q, x, y, [](std::size_t, bool) {});
}

inline std::optional<WeightedBinaryPairFlipPlan> weighted_binary_pair_flip_plan(
        std::string_view p, std::string_view q, std::uint64_t x, std::uint64_t y) {
    std::vector<std::size_t> pos;
    std::vector<bool> use_walk;
    const auto cost = weighted_binary_pair_flip_detail::solve(p,q,x,y,[&](std::size_t i, bool walk) {
        pos.push_back(i); use_walk.push_back(walk);
    });
    if (!cost) return std::nullopt;
    WeightedBinaryPairFlipPlan plan{*cost, 0, {}};
    std::size_t waiting = p.size();
    for (std::size_t k = pos.size(); k > 0;) {
        if (use_walk[k-1]) {
            const auto l = pos[k-2], r = pos[k-1];
            plan.blocks.push_back({BinaryPairFlipKind::adjacent_walk,l,r});
            plan.operations += r - l;
            k -= 2;
        } else {
            const auto i = pos[--k];
            if (waiting == p.size()) waiting = i;
            else {
                plan.blocks.push_back({BinaryPairFlipKind::arbitrary_pair,i,waiting});
                ++plan.operations; waiting = p.size();
            }
        }
    }
    return plan;
}
} // namespace eez::daily
