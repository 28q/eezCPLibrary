#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedQuotaGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedQuotaGroups.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::vector<std::size_t>>>
nested_quota_groups(std::span<const unsigned> sizes, std::span<const unsigned> caps) {
    std::vector<std::size_t> cnt(caps.size());
    for (auto x : sizes) {
        if (!x || x > caps.size())
            throw std::invalid_argument("size in 1..K");
        ++cnt[x - 1];
    }
    std::size_t total = 0, g = 0;
    for (std::size_t k = caps.size(); k--;) {
        total += cnt[k];
        if (!caps[k]) {
            if (total)
                return std::nullopt;
        } else
            g = std::max(g, total / caps[k] + (total % caps[k] != 0));
    }
    std::vector<std::vector<std::size_t>> z(g);
    std::vector<std::size_t> order(sizes.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) { return sizes[a] > sizes[b]; });
    for (std::size_t i = 0; i < order.size(); ++i)
        z[i % g].push_back(order[i]);
    return z;
}
} // namespace eez::daily
