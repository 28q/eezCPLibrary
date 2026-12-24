#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainingMultiplierBottleneck.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TrainingMultiplierBottleneck.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_trained_product_cap_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_trained_product_cap_detail
inline std::uint64_t minimum_trained_product_cap(std::span<const std::uint32_t> p,
                                                 std::span<const std::uint32_t> f,
                                                 std::uint64_t k) {
    using namespace minimum_trained_product_cap_detail;

    check(p.size());
    check(f.size());
    if (p.size() != f.size())
        throw std::invalid_argument("different lengths");
    std::vector<std::uint32_t> a(p.begin(), p.end()), b(f.begin(), f.end());
    std::sort(a.begin(), a.end());
    std::sort(b.rbegin(), b.rend());
    U lo = 0, hi = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        hi = std::max(hi, U(a[i]) * b[i]);
    while (lo < hi) {
        U m = lo + (hi - lo) / 2, req = 0;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (b[i] && a[i] > m / b[i])
                req += a[i] - m / b[i];
        if (req <= k)
            hi = m;
        else
            lo = m + 1;
    }
    return lo;
}
} // namespace eez::daily
