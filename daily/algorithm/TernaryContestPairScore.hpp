#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryContestPairScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryContestPairScore.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline std::int64_t ternary_contest_pair_score(std::array<std::uint32_t, 3> a,
                                               std::array<std::uint32_t, 3> b) {
    using I = std::int64_t;
    if (I(a[0]) + a[1] + a[2] != I(b[0]) + b[1] + b[2])
        throw std::invalid_argument("card counts");
    I wins = std::min(a[2], b[1]);
    return 2 * (wins - std::max<I>(0, I(b[2]) - a[0] - a[2] + wins));
}
} // namespace eez::daily
