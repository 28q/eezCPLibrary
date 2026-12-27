#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestLegMajorityRemoval.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLegMajorityRemoval.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t, std::uint32_t>>
longest_leg_majority_removal(std::span<const std::pair<std::uint32_t, std::uint32_t>> a) {
    using U = std::uint64_t;
    if (a.empty())
        return std::nullopt;
    if (a.size() > 1000000)
        throw std::length_error("leg count");
    std::vector<std::pair<unsigned, unsigned>> p(a.begin(), a.end());
    std::sort(p.begin(), p.end());
    std::vector<unsigned> cost;
    U longer = 0;
    for (auto [l, c] : p) {
        (void)l;
        cost.push_back(c);
        longer += c;
    }
    std::sort(cost.begin(), cost.end());
    cost.erase(std::unique(cost.begin(), cost.end()), cost.end());
    std::vector<std::size_t> cnt(cost.size() + 1);
    std::vector<U> sum(cost.size() + 1);
    auto cheapest = [&](std::size_t k) {
        if (!k)
            return U{0};
        std::size_t at = 0;
        U v = 0;
        for (auto step = std::bit_floor(cost.size()); step; step /= 2) {
            auto n = at + step;
            if (n < cnt.size() && cnt[n] < k) {
                k -= cnt[n];
                v += sum[n];
                at = n;
            }
        }
        return v + U(k) * cost[at];
    };
    std::pair<U, unsigned> best{std::numeric_limits<U>::max(), 0};
    for (std::size_t i = 0; i < p.size();) {
        auto j = i;
        while (j < p.size() && p[j].first == p[i].first)
            longer -= p[j++].second;
        auto keep = j - i - 1;
        best = std::min(best, std::pair{longer + cheapest(i > keep ? i - keep : 0), p[i].first});
        for (; i < j; ++i) {
            auto c = p[i].second;
            auto t =
                static_cast<std::size_t>(std::lower_bound(cost.begin(), cost.end(), c) - cost.begin()) + 1;
            for (; t < cnt.size(); t += t & -t) {
                ++cnt[t];
                sum[t] += c;
            }
        }
    }
    return best;
}
} // namespace eez::daily
