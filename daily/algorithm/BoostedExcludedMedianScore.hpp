#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostedExcludedMedianScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedExcludedMedianScore.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t boosted_excluded_median_score(std::span<const std::uint32_t> a,
                                                   std::span<const unsigned> f, std::uint64_t k) {
    using U = std::uint64_t;
    auto n = a.size();
    if (n < 2 || n > 1000000 || f.size() != n || k > 1000000000000000000ULL)
        throw std::invalid_argument("domain");
    for (auto x : f)
        if (x > 1)
            throw std::invalid_argument("flag");
    std::vector<std::size_t> p(n);
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return a[i] < a[j]; });
    std::size_t t = (n - 2) / 2, fixed = n;
    U best = 0;
    for (std::size_t j = 0; j < n; ++j) {
        auto i = p[j];
        if (f[i])
            best = std::max(best, U(a[i]) + k + a[p[t + (j <= t)]]);
        else
            fixed = i;
    }
    if (fixed == n)
        return best;
    auto enough = [&](U x) {
        std::size_t have = 0;
        U rem = k;
        for (auto it = p.rbegin(); it != p.rend(); ++it) {
            auto j = *it;
            if (j == fixed)
                continue;
            if (a[j] >= x)
                ++have;
            else if (f[j] && x - a[j] <= rem) {
                rem -= x - a[j];
                ++have;
            }
        }
        return have >= n - 1 - t;
    };
    U l = 0, r = U(a[p.back()]) + k + 1;
    while (r - l > 1) {
        auto m = (l + r) / 2;
        if (enough(m))
            l = m;
        else
            r = m;
    }
    return std::max(best, U(a[fixed]) + l);
}
} // namespace eez::daily
