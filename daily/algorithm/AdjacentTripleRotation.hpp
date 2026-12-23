#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentTripleRotation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// In this phase, bring the token currently at "from" to "to" (from > to).
// The (from-to)/2 starts are from-2, from-4, ...; for odd distance append to twice.
struct AdjacentTriplePhase { int from, to; };
struct AdjacentTripleRotationPlan {
    std::uint64_t operation_count = 0;  // count of THIS witness, not generally minimum
    std::vector<AdjacentTriplePhase> phases;

    template<class Visit>
    void for_each_move(Visit visit) const {
        for (auto [from,to] : phases) {
            while (from - to >= 2) { from -= 2; visit(from); }
            if (from != to) { visit(to); visit(to); }
        }
    }
};

namespace adjacent_triple_detail {
// Assign distinct source-position tokens to target positions. If the stable
// assignment is odd, two equal-valued tokens can swap destinations at no cost.
template<class Seq>
std::optional<std::vector<int>> assignment(const Seq& p, const Seq& q) {
    if (p.size() != q.size()) return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("AdjacentTripleRotation: length exceeds INT32_MAX");
    const auto n = static_cast<int>(p.size());
    struct Occurrences { std::vector<int> ids; std::size_t used = 0; };
    std::map<typename Seq::value_type,Occurrences> source;
    for (int i = 0; i < n; ++i) source[p[std::size_t(i)]].ids.push_back(i);
    std::vector<int> target(n);
    int first = n, last = -1;
    for (int i = 0; i < n; ++i) {
        auto it = source.find(q[std::size_t(i)]);
        if (it == source.end() || it->second.used == it->second.ids.size()) return std::nullopt;
        auto& occ = it->second;
        target[i] = occ.ids[occ.used++];
        if (target[i] != i) { first = std::min(first, i); last = i; }
    }
    std::vector<bool> seen(n);
    bool odd = false;
    for (int i = 0; i < n; ++i) if (!seen[i]) {
        for (int j = target[i]; j != i; j = target[j]) {
            seen[j] = true;
            odd = !odd;
        }
        seen[i] = true;
    }
    if (odd) {
        // Prefer a pair near the changed block instead of disturbing a long
        // matching prefix just because that value also occurs near index 0.
        int twin1 = -1, twin2 = -1;
        std::pair<int,int> best{n,n};
        for (const auto& entry : source) {
            const auto& ids = entry.second.ids;
            for (std::size_t j = 1; j < ids.size(); ++j) {
                const int a = ids[j-1], b = ids[j];
                const std::pair score{std::max(last, b) - std::min(first, a), b-a};
                if (score < best) { best = score; twin1 = a; twin2 = b; }
            }
        }
        if (twin1 < 0) return std::nullopt;
        std::iter_swap(std::find(target.begin(), target.end(), twin1),
                       std::find(target.begin(), target.end(), twin2));
    }
    return target;
}
}  // namespace adjacent_triple_detail

template<class Seq>
bool adjacent_triple_rotation_reachable(const Seq& p, const Seq& q) {
    return adjacent_triple_detail::assignment(p, q).has_value();
}

// Each emitted i means one RIGHT rotation: (a[i],a[i+1],a[i+2]) -> (c,a,b).
// The compressed plan has O(N) phases even when its witness has Theta(N^2) moves.
template<class Seq>
std::optional<AdjacentTripleRotationPlan> adjacent_triple_rotation_plan(const Seq& p, const Seq& q) {
    auto target = adjacent_triple_detail::assignment(p, q);
    if (!target) return std::nullopt;
    const auto n = static_cast<int>(target->size());
    AdjacentTripleRotationPlan result;
    std::vector<int> slot(n);
    std::iota(slot.begin(), slot.end(), 0);
    auto token = slot;
    FenwickTree<int> active(std::vector<int>(std::size_t(n), 1));
    for (int i = 0; i < n - 2; ++i) {
        const int pos = slot[(*target)[i]];
        const int d = active.prefix_sum(pos);
        if (d) {
            result.phases.push_back({i + d, i});
            result.operation_count += std::uint64_t(d / 2) + 2U * (d % 2);
        }
        active.add(pos, -1);
        if (d % 2) {
            // The last two right rotations send [a, target, b] to [target, b, a].
            // Removing target from the active order therefore swaps its first two survivors.
            auto a = active.lower_bound(1), b = active.lower_bound(2);
            std::swap(slot[token[a]], slot[token[b]]);
            std::swap(token[a], token[b]);
        }
    }
    // The two untouched positions agree because all our moves preserve parity.
    return result;
}

}  // namespace eez::daily
