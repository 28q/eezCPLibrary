#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WithoutReplacementColorProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WithoutReplacementColorProfile.hpp.html
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

#include "../math/PrimeCombinatorics.hpp"

namespace eez::daily {
inline std::vector<std::uint32_t> without_replacement_color_profile(std::span<const std::uint32_t> counts) {
    using U = std::uint64_t;
    constexpr unsigned mod = 998244353;
    unsigned n = 0, colors = 0;
    for (auto x : counts) {
        if (x > 50000 - n)
            throw std::length_error("total population");
        n += x;
        colors += x != 0;
    }
    std::vector<unsigned> h(n + 1), out(n + 1), active;
    for (auto x : counts)
        if (x && !h[x]++)
            active.push_back(x);
    PrimeCombinatorics comb(mod, n);
    for (unsigned k = 1; k <= n; ++k) {
        U missed = 0;
        for (auto f : active)
            missed = (missed + U(h[f]) * comb.choose(n - f, k)) % mod;
        auto inv = U(comb.factorial(k)) * comb.factorial(n - k) % mod * comb.inv_factorial(n) % mod;
        out[k] = static_cast<unsigned>((colors + mod - missed * inv % mod) % mod);
    }
    return out;
}
} // namespace eez::daily
