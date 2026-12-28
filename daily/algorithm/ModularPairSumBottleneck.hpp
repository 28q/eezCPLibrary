#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModularPairSumBottleneck.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ModularPairSumBottleneck.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint32_t, std::vector<std::pair<std::size_t, std::size_t>>>
modular_pair_sum_bottleneck(std::span<const std::uint32_t> a, std::uint32_t m) {
    using U = std::uint64_t;
    auto n = a.size();
    if (!m || n % 2)
        throw std::invalid_argument("modulus or parity");
    std::vector<std::size_t> o(n);
    std::iota(o.begin(), o.end(), 0);
    for (auto v : a)
        if (v >= m)
            throw std::invalid_argument("residue");
    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i] < a[j]; });
    auto sum = [&](auto i, auto j) { return U(a[o[i]]) + a[o[j]]; };
    std::size_t lo = 0, hi = n / 2;
    while (lo < hi) {
        auto k = lo + (hi - lo + 1) / 2;
        bool ok = true;
        for (std::size_t i = 0; i < k; ++i)
            if (sum(n - 2 * k + i, n - 1 - i) < m) {
                ok = false;
                break;
            }
        if (ok)
            lo = k;
        else
            hi = k - 1;
    }
    std::vector<std::pair<std::size_t, std::size_t>> z;
    std::uint32_t best = 0;
    const auto split = n - 2 * lo;
    for (auto [l, r] : std::array{std::pair{std::size_t(0), split}, std::pair{split, n}})
        while (l < r) {
            --r;
            z.emplace_back(o[l], o[r]);
            best = std::max(best, static_cast<std::uint32_t>(sum(l, r) % m));
            ++l;
        }
    return {best, std::move(z)};
}
} // namespace eez::daily
