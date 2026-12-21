#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedPalindromePartition.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WeightedPalindromePartition.hpp.html
#include "Eertree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

struct WeightedPalindromePartition {
    std::int64_t cost;
    std::vector<std::size_t> boundaries;
};

inline std::optional<WeightedPalindromePartition>
weighted_palindrome_partition(std::string_view text,
                              std::span<const std::optional<std::int64_t>> start_cost) {
    if (text.size() != start_cost.size())
        throw std::invalid_argument("weighted palindrome partition cost length mismatch");
    if (text.size() > 9000000)
        throw std::length_error("weighted palindrome partition length limit");
    constexpr auto limit = 1000000000000LL;
    constexpr auto inf = std::numeric_limits<std::int64_t>::max();
    for (std::size_t i = 0; i < text.size(); ++i) {
        const auto c = start_cost[i];
        if (text[i] < 'a' || text[i] > 'z' || (c && (*c < -limit || *c > limit)))
            throw std::invalid_argument("weighted palindrome partition requires lowercase and bounded costs");
    }
    if (text.empty()) return WeightedPalindromePartition{0, {0}};
    if (!start_cost[0]) return std::nullopt;
    const int n = static_cast<int>(text.size());
    Eertree tree(text.size());
    struct Choice { std::int64_t cost = inf; int start = -1; };
    struct Series { int diff = 0, next = 0; Choice best; };
    std::vector<Series> meta(2);
    std::vector<std::int64_t> ready(n,inf);
    std::vector<int> parents(n+1,-1);
    ready[0] = *start_cost[0];
    std::int64_t cost = inf;
    const auto improve = [](Choice& dst, Choice src) {
        if (src.cost < dst.cost || (src.cost == dst.cost && src.start < dst.start)) dst = src;
    };

    for (int r = 1; r <= n; ++r) {
        const int last = tree.append(text[r-1]);
        if (std::size_t(last) == meta.size()) {
            const int s = tree.suffix_link(last), d = tree.length(last) - tree.length(s);
            meta.push_back({d, d == meta[s].diff ? meta[s].next : s, {}});
        }
        Choice answer;
        for (int v = last; tree.length(v) > 0; v = meta[v].next) {
            auto& series = meta[v];
            const int start = r - tree.length(series.next) - series.diff;
            series.best = ready[start] == inf ? Choice{} : Choice{ready[start], start};
            const auto& suff = meta[tree.suffix_link(v)];
            // This same-difference cache represents shifted suffix lengths at the
            // current endpoint; their left endpoints (and costs) have not changed.
            if (series.diff == suff.diff) improve(series.best,suff.best);
            improve(answer,series.best);
        }
        cost = answer.cost;
        parents[r] = answer.start;
        if (r < n && cost != inf && start_cost[r]) ready[r] = cost + *start_cost[r];
    }
    if (cost == inf) return std::nullopt;
    WeightedPalindromePartition out{cost,{text.size()}};
    for (int r = n; r != 0;)
        out.boundaries.push_back(static_cast<std::size_t>(r = parents[r]));
    std::reverse(out.boundaries.begin(),out.boundaries.end());
    return out;
}

} // namespace eez::daily
