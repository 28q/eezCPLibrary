#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedCookieTopTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedCookieTopTotals.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> repeated_cookie_top_totals(std::span<const std::int32_t> values,
                                                            std::uint32_t k, std::size_t x) {
    using S = std::int64_t;
    if (x > 1000000)
        throw std::length_error("output limit");
    if (!x)
        return {};
    if (!k)
        return {0};
    if (values.empty())
        return {};
    std::vector<std::int32_t> a(values.begin(), values.end());
    std::sort(a.begin(), a.end(), std::greater<>());
    using T = std::tuple<S, std::size_t, std::uint32_t>;
    std::priority_queue<T> q;
    q.emplace(S(k) * a[0], 0, 0);
    std::vector<S> z;
    while (!q.empty() && z.size() < x) {
        auto [s, i, h] = q.top();
        q.pop();
        z.push_back(s);
        if (!h) {
            if (a.size() > 1)
                q.emplace(s + (S(a[1]) - a[0]), 1, 1);
        } else {
            if (i + 1 < a.size())
                q.emplace(s + (S(a[i + 1]) - a[i]), i + 1, h);
            if (h < k)
                q.emplace(s + (S(a[i]) - a[0]), i, h + 1);
        }
    }
    return z;
}
} // namespace eez::daily
