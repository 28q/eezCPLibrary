#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FancyDenominationPayment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FancyDenominationPayment.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
struct FancyPayment {
    std::uint64_t extra, ones, large;
};
inline FancyPayment fancy_denomination_payment(std::uint64_t m, std::uint64_t k, std::uint64_t ones,
                                               std::uint64_t large) {
    using U = std::uint64_t;
    if (!k || std::max({m, ones, large}) > 1000000000000000000ULL)
        throw std::invalid_argument("coin limits");
    U up = m / k, cut = m > ones ? (m - ones) / k : 0;
    FancyPayment z{m + 1, 0, 0};
    for (U v : {U{0}, up, std::min(large, up), cut, std::min(cut + 1, up)}) {
        U o = m - v * k, c = (v > large ? v - large : 0) + (o > ones ? o - ones : 0);
        if (c < z.extra)
            z = {c, o, v};
    }
    return z;
}
} // namespace eez::daily
