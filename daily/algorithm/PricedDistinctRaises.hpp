#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedDistinctRaises.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedDistinctRaises.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::vector<std::uint64_t>>
priced_distinct_raises(std::span<const std::pair<std::uint32_t, std::uint32_t>> a) {
    using U = std::uint64_t;
    auto n = a.size();
    if (n > 100000)
        throw std::length_error("items");
    std::vector<std::size_t> o(n);
    std::iota(o.begin(), o.end(), 0);
    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i].first < a[j].first; });
    std::priority_queue<std::pair<unsigned, std::size_t>> q;
    std::vector<U> z(n);
    U time = 0, cost = 0;
    for (std::size_t j = 0; j < n || !q.empty(); ++time) {
        if (q.empty())
            time = std::max<U>(time, a[o[j]].first);
        while (j < n && a[o[j]].first <= time) {
            q.emplace(a[o[j]].second, o[j]);
            ++j;
        }
        auto [w, i] = q.top();
        q.pop();
        z[i] = time;
        U g = (time - a[i].first) * w;
        if (g > std::numeric_limits<U>::max() - cost)
            throw std::overflow_error("cost");
        cost += g;
    }
    return {cost, std::move(z)};
}
} // namespace eez::daily
