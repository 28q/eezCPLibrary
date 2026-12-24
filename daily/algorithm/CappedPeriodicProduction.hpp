#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedPeriodicProduction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedPeriodicProduction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace earliest_stock_completion_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace earliest_stock_completion_detail
inline std::optional<std::uint64_t> earliest_stock_completion(std::span<const std::uint32_t> period,
                                                              std::span<const std::uint32_t> quota,
                                                              std::uint64_t target) {
    using namespace earliest_stock_completion_detail;

    check(period.size());
    check(quota.size());
    if (period.size() != quota.size())
        throw std::invalid_argument("length mismatch");
    U total = 0, hi = 0;
    for (std::size_t i = 0; i < period.size(); ++i) {
        if (!period[i])
            throw std::invalid_argument("zero period");
        total += quota[i];
        hi = std::max(hi, U(quota[i]) * period[i]);
    }
    if (!target)
        return 0;
    if (target > total)
        return std::nullopt;
    U lo = 0;
    while (lo + 1 < hi) {
        U m = lo + (hi - lo) / 2, s = 0;
        for (std::size_t i = 0; i < period.size(); ++i)
            s += std::min<U>(quota[i], m / period[i]);
        if (s >= target)
            hi = m;
        else
            lo = m;
    }
    return hi;
}
} // namespace eez::daily
