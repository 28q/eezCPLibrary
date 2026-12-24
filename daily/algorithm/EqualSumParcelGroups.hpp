#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualSumParcelGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumParcelGroups.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace equal_sum_parcel_groups_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace equal_sum_parcel_groups_detail
inline bool equal_sum_parcel_groups(std::span<const std::uint32_t> a, std::uint32_t k) {
    using namespace equal_sum_parcel_groups_detail;

    check(a.size());
    if (a.size() > 22)
        throw std::length_error("at most 22 items");
    if (!k)
        return a.empty();
    if (k > a.size())
        return false;
    U s = 0;
    for (auto x : a)
        s += x;
    if (s % k)
        return false;
    U t = s / k;
    if (!t)
        return true;
    const unsigned full = (1u << a.size()) - 1;
    const U bad = std::numeric_limits<U>::max();
    std::vector<U> rem(full + 1, bad);
    rem[0] = 0;
    for (unsigned m = 0; m < full; ++m)
        if (rem[m] != bad)
            for (unsigned j = 0; j < a.size(); ++j)
                if (!(m >> j & 1) && rem[m] + a[j] <= t) {
                    U x = rem[m] + a[j];
                    rem[m | 1u << j] = (x == t ? 0 : x);
                }
    return rem[full] != bad;
}
} // namespace eez::daily
