#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelfFundedGroupPairing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SelfFundedGroupPairing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::size_t, std::size_t>>
self_funded_group_pairing(std::span<const std::pair<std::uint32_t, std::uint32_t>> a) {
    std::vector<std::pair<std::int64_t, std::size_t>> v;
    for (std::size_t i = 0; i < a.size(); ++i)
        v.emplace_back(std::int64_t(a[i].second) - a[i].first, i);
    std::sort(v.begin(), v.end());
    std::vector<std::pair<std::size_t, std::size_t>> z;
    std::size_t l = 0, r = v.size();
    while (r - l >= 2) {
        if (v[l].first + v[r - 1].first >= 0) {
            --r;
            z.emplace_back(v[l].second, v[r].second);
        }
        ++l;
    }
    return z;
}
} // namespace eez::daily
