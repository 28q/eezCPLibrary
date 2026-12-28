#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoThresholdColorSwapCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThresholdColorSwapCount.hpp.html
#include "../data-structure/UnionFind.hpp"
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint32_t two_threshold_color_swap_count(std::span<const std::pair<int, std::uint32_t>> a,
                                                    std::uint64_t same, std::uint64_t diff) {
    using U = std::uint64_t;
    constexpr U mod = 1000000007;
    if (a.size() > 1000000)
        throw std::length_error("balls");
    int n = static_cast<int>(a.size());
    if (!n)
        return 1;
    UnionFind d(n);
    std::map<int, int> m;
    int g = 0, other = -1;
    for (int i = 0; i < n; ++i) {
        auto [t, new_color] = m.emplace(a[i].first, i);
        if (!new_color && a[i].second < a[t->second].second)
            t->second = i;
        if (a[i].second < a[g].second)
            g = i;
    }
    for (auto [c, i] : m)
        if (c != a[g].first && (other < 0 || a[i].second < a[other].second))
            other = i;
    for (int i = 0; i < n; ++i) {
        int s = m.at(a[i].first), t = a[i].first == a[g].first ? other : g;
        if (U(a[i].second) + a[s].second <= same)
            d.merge(i, s);
        if (t >= 0 && U(a[i].second) + a[t].second <= diff)
            d.merge(i, t);
    }
    std::map<std::pair<int, int>, int> freq;
    for (int i = 0; i < n; ++i)
        ++freq[{d.leader(i), a[i].first}];
    std::vector<U> fac(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    U z = 1, den = 1;
    for (int i = 0; i < n; ++i)
        if (d.leader(i) == i)
            z = z * fac[d.size(i)] % mod;
    for (auto [key, k] : freq) {
        (void)key;
        den = den * fac[k] % mod;
    }
    for (U k = mod - 2; k; k /= 2, den = den * den % mod)
        if (k % 2)
            z = z * den % mod;
    return static_cast<std::uint32_t>(z);
}
} // namespace eez::daily
