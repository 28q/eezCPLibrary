#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBagNesting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBagNesting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <vector>

namespace eez::daily {
inline std::vector<std::vector<std::size_t>> balanced_bag_nesting(std::span<const std::int32_t> a) {
    if (a.empty())
        return {};
    std::vector<std::size_t> p(a.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return a[i] < a[j]; });
    std::size_t g = 0;
    for (std::size_t i = 0; i < p.size();) {
        auto j = i + 1;
        while (j < p.size() && a[p[i]] == a[p[j]])
            ++j;
        g = std::max(g, j - i);
        i = j;
    }
    std::vector<std::vector<std::size_t>> z(g);
    for (std::size_t i = 0; i < p.size(); ++i)
        z[i % g].push_back(p[i]);
    return z;
}
} // namespace eez::daily
