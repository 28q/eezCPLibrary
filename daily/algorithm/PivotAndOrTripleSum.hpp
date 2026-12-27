#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotAndOrTripleSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotAndOrTripleSum.hpp.html
#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t pivot_and_or_triple_sum(std::span<const std::uint64_t> a,
                                             std::uint32_t mod = 1000000007) {
    if (!mod)
        throw std::invalid_argument("nonzero modulus");
    using U = std::uint64_t;
    std::array<U, 64> cnt{}, w{};
    w[0] = 1 % mod;
    for (int j = 1; j < 64; ++j)
        w[j] = 2 * w[j - 1] % mod;
    for (auto x : a)
        for (unsigned j = 0; j < 64; ++j)
            cnt[j] += (x >> j) & 1U;
    U ans = 0, n = a.size() % mod;
    for (auto x : a) {
        U p = 0, q = 0;
        for (unsigned j = 0; j < 64; ++j) {
            U part = (cnt[j] % mod) * w[j] % mod;
            if ((x >> j) & 1U) {
                p = (p + part) % mod;
                q = (q + n * w[j]) % mod;
            } else
                q = (q + part) % mod;
        }
        ans = (ans + p * q) % mod;
    }
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
