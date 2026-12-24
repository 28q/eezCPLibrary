#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplashDamageRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SplashDamageRounds.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_splash_damage_rounds_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_splash_damage_rounds_detail
inline std::optional<std::uint64_t> minimum_splash_damage_rounds(std::span<const std::uint32_t> hp,
                                                                 std::uint32_t base,
                                                                 std::uint32_t extra) {
    using namespace minimum_splash_damage_rounds_detail;

    check(hp.size());
    U hi = 0;
    for (U x : hp)
        hi += x;
    if (!hi)
        return 0;
    if (!base && !extra)
        return std::nullopt;
    auto ok = [&](U rounds) {
        U needs = 0;
        for (U x : hp) {
            if (!x || (base && rounds >= (x + base - 1) / base))
                continue;
            if (!extra)
                return false;
            U rem = x - rounds * base;
            needs += (rem + extra - 1) / extra;
            if (needs > rounds)
                return false;
        }
        return true;
    };
    U lo = 0;
    while (lo + 1 < hi) {
        U mid = lo + (hi - lo) / 2;
        if (ok(mid))
            hi = mid;
        else
            lo = mid;
    }
    return hi;
}
} // namespace eez::daily
