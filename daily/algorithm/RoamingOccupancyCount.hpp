#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoamingOccupancyCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoamingOccupancyCount.hpp.html
#include <cstdint>
#include <stdexcept>

#include "../math/PrimeCombinatorics.hpp"

namespace eez::daily {
inline std::uint32_t roaming_occupancy_count(unsigned n, std::uint64_t k) {
    constexpr std::uint32_t mod = 1000000007;
    if (!n || n > 200000)
        throw std::out_of_range("room count");
    if (n == 1)
        return !k;
    if (n == 2)
        return k % 2 ? 2 : 1;
    PrimeCombinatorics c(mod, n);
    std::uint64_t ans = k != 1;
    for (unsigned d = 1; d < n && d <= k; ++d)
        ans = (ans + std::uint64_t(c.choose(n, d)) * c.choose(n - 1, d)) % mod;
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
