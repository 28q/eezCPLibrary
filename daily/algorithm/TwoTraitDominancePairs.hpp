#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTraitDominancePairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTraitDominancePairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace strict_dominance_bag_pairs_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace strict_dominance_bag_pairs_detail
inline std::vector<std::pair<std::size_t, std::size_t>>
strict_dominance_bag_pairs(std::span<const std::uint32_t> rx, std::span<const std::uint32_t> ry,
                           std::span<const std::uint32_t> bx, std::span<const std::uint32_t> by) {
    using namespace strict_dominance_bag_pairs_detail;

    check(rx.size());
    check(ry.size());
    check(bx.size());
    check(by.size());
    if (rx.size() != ry.size() || bx.size() != by.size())
        throw std::invalid_argument("different lengths");
    auto order = [](auto s) {
        std::vector<std::size_t> z;
        for (std::size_t i = 0; i < s.size(); ++i)
            z.push_back(i);
        std::sort(z.begin(), z.end(),
                  [&](auto i, auto j) { return s[i] != s[j] ? s[i] < s[j] : i < j; });
        return z;
    };
    auto r = order(rx), b = order(bx);
    std::map<std::pair<U, std::size_t>, bool> avail;
    std::size_t j = 0;
    std::vector<std::pair<std::size_t, std::size_t>> ans;
    for (auto t : b) {
        while (j < r.size() && rx[r[j]] < bx[t]) {
            avail.emplace(std::pair{ry[r[j]], r[j]}, true);
            ++j;
        }
        auto it = avail.lower_bound({by[t], 0});
        if (it != avail.begin()) {
            --it;
            ans.emplace_back(it->first.second, t);
            avail.erase(it);
        }
    }
    return ans;
}
} // namespace eez::daily
