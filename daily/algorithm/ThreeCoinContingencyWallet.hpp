#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCoinContingencyWallet.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCoinContingencyWallet.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <span>

namespace eez::daily {
inline std::array<std::uint32_t, 3> three_coin_contingency_wallet(std::span<const std::uint32_t> a) {
    using U = std::uint32_t;
    std::array<U, 3> z{};
    std::uint64_t best = std::numeric_limits<std::uint64_t>::max();
    for (U x = 0; x < 3; ++x)
        for (U y = 0; y < 3; ++y) {
            U maxneed = 0;
            bool ok = true;
            for (U p : a) {
                U m = std::numeric_limits<U>::max();
                for (U i = 0; i <= x; ++i)
                    for (U j = 0; j <= y; ++j) {
                        U v = i + 2 * j;
                        if (v <= p && (p - v) % 3 == 0)
                            m = std::min(m, (p - v) / 3);
                    }
                if (m == std::numeric_limits<U>::max()) {
                    ok = false;
                    break;
                }
                maxneed = std::max(maxneed, m);
            }
            auto count = std::uint64_t(x) + y + maxneed;
            if (ok && count < best) {
                best = count;
                z = {x, y, maxneed};
            }
        }
    return z;
}
} // namespace eez::daily
