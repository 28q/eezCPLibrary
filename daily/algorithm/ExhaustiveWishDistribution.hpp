#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExhaustiveWishDistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExhaustiveWishDistribution.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<std::size_t, std::vector<std::uint64_t>>>
exhaustive_wish_distribution(std::span<const std::uint64_t> a, std::uint64_t stock) {
    auto n = a.size();
    if (!n && stock)
        return std::nullopt;
    std::vector<std::size_t> ord(n);
    std::iota(ord.begin(), ord.end(), 0);
    std::sort(ord.begin(), ord.end(), [&](auto i, auto j) { return a[i] < a[j]; });
    std::vector<std::uint64_t> z(n);
    std::size_t k = 0;
    for (auto i : ord) {
        if (a[i] > stock)
            break;
        stock -= a[i];
        z[i] = a[i];
        ++k;
    }
    if (stock) {
        if (k == n)
            --k;
        z[ord[k]] += stock;
    }
    return std::pair{k, std::move(z)};
}
} // namespace eez::daily
