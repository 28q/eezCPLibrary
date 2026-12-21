#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/HeldKarp.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/HeldKarp.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct HeldKarpResult {
    long long cost;
    std::vector<int> path;
};

// Dense directed nonnegative cost matrix; inf means absent. Cycle includes its repeated start.
inline std::optional<HeldKarpResult> held_karp(const std::vector<std::vector<long long>>& cost,
                                               int start, int finish = -1, bool cycle = false) {
    if (cost.empty() || cost.size() > 22) throw std::invalid_argument("held_karp vertex count");
    const int n = static_cast<int>(cost.size());
    constexpr auto inf = std::numeric_limits<long long>::max();
    if (start < 0 || start >= n || finish < -1 || finish >= n || (cycle && finish != -1))
        throw std::invalid_argument("held_karp terminals");
    for (const auto& row : cost) {
        if (row.size() != cost.size() ||
            !std::all_of(row.begin(), row.end(), [](long long x) { return x >= 0; }))
            throw std::invalid_argument("held_karp costs");
    }
    if (n == 1) return HeldKarpResult{0, cycle ? std::vector<int>{start, start} : std::vector<int>{start}};
    if (n >= std::numeric_limits<std::size_t>::digits) throw std::length_error("held_karp states");
    const auto states = std::size_t{1} << n, first = std::size_t{1} << start;
    if (!cycle && finish == start) return std::nullopt;
    if (states > std::vector<long long>{}.max_size() / n) throw std::length_error("held_karp table");
    std::vector<long long> dp(states * n, inf);
    std::vector<signed char> parent(states * n, -1);
    auto id = [n](std::size_t mask, int v) { return mask * n + v; };
    dp[id(first, start)] = 0;
    for (std::size_t mask = first; mask < states; ++mask) if (mask & first)
        for (int v = 0; v < n; ++v) {
            const auto d = dp[id(mask, v)];
            if (d == inf) continue;
            for (int w = 0; w < n; ++w) {
                const auto bit = std::size_t{1} << w;
                if ((mask & bit) || cost[v][w] >= inf - d) continue;
                const auto at = id(mask | bit, w);
                if (d + cost[v][w] < dp[at]) {
                    dp[at] = d + cost[v][w];
                    parent[at] = static_cast<signed char>(v);
                }
            }
        }
    int last = -1;
    long long best = inf;
    for (int v = 0; v < n; ++v) {
        if (finish != -1 && finish != v) continue;
        auto d = dp[id(states - 1, v)];
        if (d == inf) continue;
        if (cycle) {
            if (cost[v][start] >= inf - d) continue;
            d += cost[v][start];
        }
        if (d < best) best = d, last = v;
    }
    if (last == -1) return std::nullopt;
    std::vector<int> path;
    if (cycle) path.push_back(start);
    for (auto mask = states - 1; last != -1;) {
        path.push_back(last);
        const int prev = parent[id(mask, last)];
        mask ^= std::size_t{1} << last;
        last = prev;
    }
    std::reverse(path.begin(), path.end());
    return HeldKarpResult{best, std::move(path)};
}
} // namespace eez::daily
