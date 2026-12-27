#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwissBracketPrizeRanks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwissBracketPrizeRanks.hpp.html
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint64_t> swiss_bracket_prize_ranks(unsigned r, std::uint64_t prizes) {
    using U = std::uint64_t;
    if (r > 62)
        throw std::out_of_range("rounds");
    U n = U{1} << r;
    if (prizes == 0 || prizes > n)
        throw std::out_of_range("prizes");
    auto worst = [&](U s) {
        U rank = 0, m = n;
        while (s) {
            m /= 2;
            rank += m;
            s = (s - 1) / 2;
        }
        return rank;
    };
    auto last = [&](bool guaranteed) {
        U l = 0, h = n;
        while (h - l > 1) {
            U m = (l + h) / 2;
            auto rank = guaranteed ? worst(m) : n - 1 - worst(n - 1 - m);
            if (rank < prizes)
                l = m;
            else
                h = m;
        }
        return l;
    };
    return {last(true), last(false)};
}
} // namespace eez::daily
