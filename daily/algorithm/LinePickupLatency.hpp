#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePickupLatency.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LinePickupLatency.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <map>
#include <utility>
namespace eez::daily {
// Pay one waiting charge w per time unit until first visiting each location.
inline std::uint64_t line_pickup_latency(std::int32_t start, std::span<const std::int32_t> pos,
                                         std::span<const std::uint32_t> weights,
                                         std::size_t max_locations = 6000) {
    using namespace transport_detail;
    check(pos.size() == weights.size());
    size(pos.size());
    std::map<std::int32_t, U> mass;
    mass[start] = 0;
    for (std::size_t i = 0; i < pos.size(); ++i)
        mass[pos[i]] += weights[i];
    if (mass.size() > max_locations)
        throw std::length_error("line pickup latency: too many locations");
    const int n = size(mass.size());
    int s = 0;
    std::vector<std::int64_t> x;
    std::vector<U> pref{0};
    for (auto [p, w] : mass) {
        if (p == start)
            s = int(x.size());
        x.push_back(p);
        pref.push_back(pref.back() + w);
    }
    using O = std::optional<U>;
    struct Pair {
        O l, r;
    };
    std::vector<Pair> dp(n), next(n);
    dp[s] = {U(0), U(0)};
    auto put = [](O &best, O cost, U d, U w) {
        if (!cost || (w && d > (std::numeric_limits<U>::max() - *cost) / w))
            return;
        U v = *cost + d * w;
        if (!best || *best > v)
            best = v;
    };
    for (int k = 1; k < n; ++k) {
        std::fill(next.begin(), next.end(), Pair{});
        for (int l = std::max(0, s - k + 1); l <= std::min(s, n - k); ++l) {
            int r = l + k - 1;
            U w = pref.back() - (pref[r + 1] - pref[l]);
            if (l > 0) {
                put(next[l - 1].l, dp[l].l, x[l] - x[l - 1], w);
                put(next[l - 1].l, dp[l].r, x[r] - x[l - 1], w);
            }
            if (r + 1 < n) {
                put(next[l].r, dp[l].l, x[r + 1] - x[l], w);
                put(next[l].r, dp[l].r, x[r + 1] - x[r], w);
            }
        }
        dp.swap(next);
    }
    auto a = dp[0].l, b = dp[0].r;
    if (!a && !b)
        throw std::overflow_error("line pickup latency");
    if (!b)
        return *a;
    if (!a)
        return *b;
    return std::min(*a, *b);
}
} // namespace eez::daily
