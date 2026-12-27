#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictBallotLeadFraction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBallotLeadFraction.hpp.html
#include <cstdint>
#include <numeric>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint64_t> strict_ballot_lead_fraction(std::uint32_t a, std::uint32_t b) {
    if (!a && !b)
        return {1, 1};
    if (a <= b)
        return {0, 1};
    std::uint64_t n = a - b, d = std::uint64_t(a) + b, g = std::gcd(n, d);
    return {n / g, d / g};
}
} // namespace eez::daily
