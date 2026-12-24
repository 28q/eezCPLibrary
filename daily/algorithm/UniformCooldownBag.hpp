#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformCooldownBag.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformCooldownBag.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_cooldown_time_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_cooldown_time_detail
inline std::uint64_t minimum_cooldown_time(std::span<const std::uint32_t> a,
                                           std::uint32_t cooldown) {
    using namespace minimum_cooldown_time_detail;

    check(a.size());
    if (a.empty())
        return 0;
    std::map<std::uint32_t, U> f;
    U peak = 0;
    for (auto x : a)
        peak = std::max(peak, ++f[x]);
    U count = 0;
    for (auto [x, v] : f) {
        (void)x;
        count += (v == peak);
    }
    return std::max<U>(a.size(), (peak - 1) * (U(cooldown) + 1) + count);
}
} // namespace eez::daily
