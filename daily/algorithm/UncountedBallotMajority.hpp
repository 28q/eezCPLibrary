#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UncountedBallotMajority.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UncountedBallotMajority.hpp.html
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::array<std::uint64_t, 3> uncounted_ballot_majority(unsigned total, unsigned first,
                                                              unsigned second, unsigned percent) {
    using U = std::uint64_t;
    if (U(first) + second > total || percent > 100)
        throw std::invalid_argument("ballot count");
    unsigned n = total - first - second;
    if (n > 62)
        throw std::length_error("remaining votes");
    std::vector<U> d(n + 1);
    d[0] = 1;
    for (unsigned i = 1; i <= n; ++i)
        for (unsigned j = i; j; --j)
            d[j] += d[j - 1];
    U w = 0, all = U{1} << n;
    for (unsigned j = 0; j <= n; ++j)
        if (U(first) + j > total / 2)
            w += d[j];
    return {w, all, w > (all / 100) * percent + (all % 100) * percent / 100};
}
} // namespace eez::daily
