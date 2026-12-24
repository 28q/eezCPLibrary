#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairDifferenceBottleneck.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairDifferenceBottleneck.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_pair_difference_cap_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_pair_difference_cap_detail
inline std::optional<std::uint64_t> minimum_pair_difference_cap(std::span<const std::uint32_t> p,
                                                                std::uint32_t k) {
    using namespace minimum_pair_difference_cap_detail;

    check(p.size());
    if (k > p.size() / 2)
        return std::nullopt;
    if (!k)
        return 0;
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U lo = 0, hi = a.back() - a.front();
    while (lo < hi) {
        U m = (lo + hi) / 2, n = 0;
        for (std::size_t i = 1; i < a.size();)
            if (a[i] - a[i - 1] <= m) {
                ++n;
                i += 2;
            } else
                ++i;
        if (n >= k)
            hi = m;
        else
            lo = m + 1;
    }
    return lo;
}
} // namespace eez::daily
