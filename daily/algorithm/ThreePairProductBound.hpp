#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePairProductBound.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePairProductBound.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t three_pair_product_bound(std::uint32_t n, std::uint32_t mod = 998244353) {
    if (n > 1000000000 || !mod)
        throw std::invalid_argument("product bound and modulus");
    using U = std::uint64_t;
    U ans = 0;
    for (U b = 1; b * b <= n; ++b) {
        U bigger = n / b - b;
        ans = (ans + 1 + 3 * (b - 1) + bigger * (3 + 6 * (b - 1))) % mod;
    }
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
