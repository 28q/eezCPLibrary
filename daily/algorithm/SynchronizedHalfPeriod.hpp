#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronizedHalfPeriod.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronizedHalfPeriod.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
synchronized_half_period(std::span<const std::uint64_t> a, std::uint64_t k) {
    using U = std::uint64_t;
    if (a.empty() || !k || k > 1000000000000000000ULL)
        throw std::invalid_argument("switch bounds");
    U t = *std::max_element(a.begin(), a.end());
    if (t > 1000000000000000000ULL)
        throw std::out_of_range("start time");
    U lo = 0, hi = k - 1;
    for (U x : a) {
        auto phase = (t - x) % (2 * k);
        if (phase < k)
            hi = std::min(hi, k - 1 - phase);
        else
            lo = std::max(lo, 2 * k - phase);
    }
    if (lo > hi)
        return std::nullopt;
    return std::pair{t + lo, t + hi};
}
} // namespace eez::daily
