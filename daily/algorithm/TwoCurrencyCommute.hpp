#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCurrencyCommute.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCurrencyCommute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <tuple>
namespace eez::daily {
struct CoinRoad {
    int to;
    std::uint32_t coins, minutes;
};
struct CoinExchange {
    std::uint32_t gain, minutes;
};
inline std::vector<std::optional<std::uint64_t>>
two_currency_commute(const std::vector<std::vector<CoinRoad>> &g,
                     std::span<const CoinExchange> exchange, int start, std::uint64_t initial,
                     std::size_t budget = 5000000) {
    using namespace transport_detail;
    int n = size(g.size());
    check(exchange.size() == g.size() && 0 <= start && start < n);
    std::uint32_t fee = 0;
    for (auto &row : g)
        for (auto e : row) {
            check(e.to >= 0 && e.to < n);
            fee = std::max(fee, e.coins);
        }
    U maxc = U(n - 1) * fee;
    if (maxc >= U(std::numeric_limits<int>::max()) || std::size_t(n) > budget / (maxc + 1))
        throw std::length_error("coin commute budget");
    int cap = int(maxc);
    using S = std::tuple<U, int, int>;
    using O = std::optional<U>;
    std::vector<O> d(std::size_t(n) * (cap + 1)), ans(n);
    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;
    auto put = [&](int v, int c, U t) {
        auto &x = d[std::size_t(v) * (cap + 1) + c];
        if (!x || t < *x) {
            x = t;
            pq.emplace(t, v, c);
        }
    };
    put(start, int(std::min(initial, maxc)), 0);
    while (!pq.empty()) {
        auto [t, v, c] = pq.top();
        pq.pop();
        if (d[std::size_t(v) * (cap + 1) + c] != t)
            continue;
        if (!ans[v])
            ans[v] = t;
        auto [gain, tm] = exchange[v];
        if (gain)
            put(v, int(std::min(maxc, U(c) + gain)), add(t, tm));
        for (auto e : g[v])
            if (U(c) >= e.coins)
                put(e.to, c - int(e.coins), add(t, e.minutes));
    }
    return ans;
}
} // namespace eez::daily
