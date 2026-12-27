#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SurprisingJuryTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SurprisingJuryTotals.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::optional<std::size_t> surprising_jury_totals(std::span<const unsigned> totals, std::size_t s,
                                                         unsigned p) {
    std::array<std::array<int, 2>, 31> t;
    for (auto &x : t)
        x = {-1, -1};
    for (unsigned a = 0; a <= 10; ++a)
        for (unsigned b = a; b <= std::min(10u, a + 2); ++b)
            for (unsigned c = b; c <= std::min(10u, a + 2); ++c) {
                auto &v = t[a + b + c][c - a == 2];
                v = std::max(v, int(c >= p));
            }
    std::size_t good = 0, possible = 0, improve = 0;
    for (auto total : totals) {
        if (total > 30)
            throw std::out_of_range("jury total");
        auto z = t[total];
        good += z[0];
        possible += z[1] >= 0;
        improve += z[1] > z[0];
    }
    if (s > possible)
        return std::nullopt;
    return good + std::min(s, improve);
}
} // namespace eez::daily
