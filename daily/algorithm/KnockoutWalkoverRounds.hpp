#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutWalkoverRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutWalkoverRounds.hpp.html
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WalkoverRoundCounts {
    unsigned total;
    std::vector<unsigned> rounds;
};
inline WalkoverRoundCounts knockout_walkover_rounds(unsigned rounds, std::span<const unsigned> withdrawn) {
    if (rounds > 20)
        throw std::out_of_range("bracket exponent");
    auto n = 1u << rounds;
    std::vector<bool> ok(n, true);
    for (auto i : withdrawn) {
        if (i >= n)
            throw std::out_of_range("competitor");
        ok[i] = false;
    }
    WalkoverRoundCounts z{0, {}};
    while (n > 1) {
        unsigned count = 0;
        for (unsigned j = 0; j < n / 2; ++j) {
            bool a = ok[2 * j], b = ok[2 * j + 1];
            count += a != b;
            ok[j] = a || b;
        }
        z.total += count;
        z.rounds.push_back(count);
        n /= 2;
    }
    return z;
}
} // namespace eez::daily
