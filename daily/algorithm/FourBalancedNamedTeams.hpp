#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourBalancedNamedTeams.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FourBalancedNamedTeams.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t four_balanced_named_teams(std::span<const std::uint32_t> w,
                                               std::uint32_t mod = 998244353, unsigned sum_cap = 1000000) {
    if (!mod)
        throw std::invalid_argument("positive modulus");
    std::uint64_t s = 0;
    for (auto x : w) {
        if (!x)
            throw std::invalid_argument("positive weights");
        s += x;
        if (s > sum_cap)
            throw std::length_error("team sum cap");
    }
    if (w.size() < 4 || s % 2)
        return 0;
    auto h = static_cast<std::size_t>(s / 2);
    std::vector<std::uint32_t> d(h + 1);
    d[0] = 1 % mod;
    for (auto x : w)
        if (x <= h) {
            for (std::size_t j = h + 1; j-- > x;)
                d[j] = static_cast<std::uint32_t>((std::uint64_t(d[j]) + d[j - x]) % mod);
        }
    std::uint64_t z = d[h];
    return static_cast<std::uint32_t>(z * ((z + std::uint64_t(mod) - 2 % mod) % mod) % mod);
}
} // namespace eez::daily
