#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DigitDP.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/DigitDP.hpp.html
#include <array>
#include <cassert>
#include <cstddef>
#include <vector>

namespace eez::daily {
// Counts 0 <= x <= bound. Padding zeros are not consumed; accept(state,false) decides for 0.
template<class Count, class Next, class Accept>
Count digit_dp(const std::vector<int>& bound, int base, int states, int initial,
               Next next, Accept accept) {
    assert(base >= 2 && states > 0 && 0 <= initial && initial < states);
    using Cell = std::array<Count, 4>;
    std::vector<Cell> dp(states), ndp(states);
    dp[initial][2] += Count{1};
    for (int lim : bound) {
        assert(0 <= lim && lim < base);
        ndp.assign(states, Cell{});
        for (int s = 0; s < states; ++s)
            for (int tight = 0; tight <= 1; ++tight)
                for (int begun = 0; begun <= 1; ++begun)
                    for (int d = 0; d <= (tight ? lim : base - 1); ++d) {
                        const bool b = begun || d;
                        const int t = b ? next(s, d) : s;
                        assert(-1 <= t && t < states);
                        if (t == -1) continue;
                        ndp[t][2 * (tight && d == lim) + b] += dp[s][2 * tight + begun];
                    }
        dp.swap(ndp);
    }
    Count ans{};
    for (int s = 0; s < states; ++s)
        for (int b = 0; b <= 1; ++b)
            if (accept(s, b)) {
                ans += dp[s][b];
                ans += dp[s][2 + b];
            }
    return ans;
}
} // namespace eez::daily
