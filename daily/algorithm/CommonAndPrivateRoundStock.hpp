#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonAndPrivateRoundStock.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAndPrivateRoundStock.hpp.html
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t common_and_private_round_stock(std::uint32_t pool, std::span<const std::uint32_t> a,
                                                    std::uint32_t mod = 998244353) {
    using U = std::uint64_t;
    auto n = a.size();
    if (!n || n > 1000000 || !mod)
        throw std::invalid_argument("stock/mod");
    U tot = std::accumulate(a.begin(), a.end(), U(pool)), q = tot / n, r = tot % n, f = 0;
    for (auto x : a) {
        if (x > q + 1)
            return 0;
        f += x > q;
    }
    if (f > r)
        return 0;
    U z = 1 % mod;
    for (U i = 0; i < f; ++i)
        z = z * (r - i) % mod;
    for (U i = 2; i <= n - f; ++i)
        z = z * i % mod;
    return static_cast<std::uint32_t>(z);
}
} // namespace eez::daily
