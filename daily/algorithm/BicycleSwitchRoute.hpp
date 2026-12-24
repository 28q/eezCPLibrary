#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BicycleSwitchRoute.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/BicycleSwitchRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <tuple>
#include <optional>
namespace eez::daily {
struct BicycleRoad {
    int to;
    std::uint32_t length;
};
// At each city you may pick its bicycle, paying edge length times current bicycle's multiplier.
inline std::optional<std::uint64_t>
bicycle_switch_route(const std::vector<std::vector<BicycleRoad>> &roads,
                     std::span<const std::uint32_t> slow, int start, int goal,
                     std::size_t budget = 5000000) {
    using namespace transport_detail;
    int n = size(roads.size());
    check(slow.size() == roads.size() && 0 <= start && start < n && 0 <= goal && goal < n);
    for (auto &v : roads)
        for (auto e : v)
            check(e.to >= 0 && e.to < n);
    std::vector<std::uint32_t> a(slow.begin(), slow.end());
    std::sort(a.begin(), a.end());
    a.erase(std::unique(a.begin(), a.end()), a.end());
    int k = size(a.size());
    if (std::size_t(n) > budget / a.size())
        throw std::length_error("bicycle budget");
    std::vector<int> rank(n);
    for (int i = 0; i < n; ++i)
        rank[i] = int(std::lower_bound(a.begin(), a.end(), slow[i]) - a.begin());
    using O = std::optional<U>;
    using S = std::tuple<U, int, int>;
    std::vector<O> d(std::size_t(n) * k);
    auto at = [&](int v, int b) -> O & { return d[std::size_t(v) * k + b]; };
    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;
    at(start, rank[start]) = 0;
    pq.emplace(0, start, rank[start]);
    while (!pq.empty()) {
        auto [t, v, b] = pq.top();
        pq.pop();
        if (at(v, b) != t)
            continue;
        if (v == goal)
            return t;
        for (auto [u, len] : roads[v]) {
            U w = U(len) * a[b];
            if (w > ~U(0) - t)
                continue;
            int j = std::min(b, rank[u]);
            auto &x = at(u, j);
            if (!x || *x > t + w) {
                x = t + w;
                pq.emplace(*x, u, j);
            }
        }
    }
    std::vector<bool> seen(n);
    seen[start] = true;
    std::vector<int> q{start};
    for (std::size_t i = 0; i < q.size(); ++i)
        for (auto e : roads[q[i]])
            if (!seen[e.to]) {
                q.push_back(e.to);
                seen[e.to] = true;
            }
    if (seen[goal])
        throw std::overflow_error("bicycle route");
    return std::nullopt;
}
} // namespace eez::daily
