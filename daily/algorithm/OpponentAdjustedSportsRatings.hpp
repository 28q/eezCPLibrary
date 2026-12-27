#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpponentAdjustedSportsRatings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OpponentAdjustedSportsRatings.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
struct OpponentAdjustedRating {
    long double wins = 0, opponents = 0, second_opponents = 0, overall = 0;
};
inline std::vector<OpponentAdjustedRating>
opponent_adjusted_sports_ratings(std::span<const std::string> table) {
    auto n = table.size();
    for (auto const &r : table)
        if (r.size() != n)
            throw std::invalid_argument("square results");
    std::vector<std::size_t> w(n), g(n);
    std::vector<OpponentAdjustedRating> v(n);
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            auto a = table[i][j], b = table[j][i];
            if (!((a == '.' && b == '.') || (i != j && ((a == '1' && b == '0') || (a == '0' && b == '1')))))
                throw std::invalid_argument("asymmetric result");
            w[i] += a == '1';
            g[i] += a != '.';
        }
        if (g[i] < 2)
            throw std::invalid_argument("each team needs two games");
        v[i].wins = static_cast<long double>(w[i]) / g[i];
    }
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j)
            if (table[i][j] != '.')
                v[i].opponents += static_cast<long double>(w[j] - (table[j][i] == '1')) / (g[j] - 1);
        v[i].opponents /= g[i];
    }
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j)
            if (table[i][j] != '.')
                v[i].second_opponents += v[j].opponents;
        v[i].second_opponents /= g[i];
        v[i].overall = (v[i].wins + 2 * v[i].opponents + v[i].second_opponents) / 4;
    }
    return v;
}
} // namespace eez::daily
