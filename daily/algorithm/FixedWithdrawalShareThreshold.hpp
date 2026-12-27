#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWithdrawalShareThreshold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWithdrawalShareThreshold.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {
inline std::optional<std::uint64_t> fixed_withdrawal_share_threshold(std::uint64_t stock, std::uint64_t goal,
                                                                     unsigned d = 10) {
    using U = std::uint64_t;
    if (d < 2 || d > 10000)
        throw std::out_of_range("loss denominator");
    if (goal > stock)
        return std::nullopt;
    if (!goal)
        return 0;
    auto enough = [&](U k) {
        U left = stock, own = 0;
        while (left >= d) {
            auto take = std::min(left, k);
            own += take;
            left -= take;
            left -= left / d;
            if (own >= goal)
                return true;
        }
        return own + left >= goal;
    };
    U l = 1, r = stock;
    while (l < r) {
        auto m = l + (r - l) / 2;
        if (enough(m))
            r = m;
        else
            l = m + 1;
    }
    return l;
}
} // namespace eez::daily
