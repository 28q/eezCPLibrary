#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFreshLabelSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFreshLabelSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_fresh_positive_sum_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_fresh_positive_sum_detail
inline std::uint64_t minimum_fresh_positive_sum(std::span<const std::uint32_t> p, std::uint32_t k) {
    using namespace minimum_fresh_positive_sum_detail;

    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U next = 1, left = k, sum = 0;
    auto take = [&](U n) {
        n = std::min(n, left);
        if (!n)
            return;
        U m = n, b = 2 * next + n - 1;
        if (m % 2)
            b /= 2;
        else
            m /= 2;
        if (b > (std::numeric_limits<U>::max() - sum) / m)
            throw std::overflow_error("fresh label sum overflow");
        sum += m * b;
        left -= n;
        next += n;
    };
    for (U x : a) {
        if (x < next)
            continue;
        take(x - next);
        if (!left)
            return sum;
        next = x + 1;
    }
    take(left);
    return sum;
}
} // namespace eez::daily
