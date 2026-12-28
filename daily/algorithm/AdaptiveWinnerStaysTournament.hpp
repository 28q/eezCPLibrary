#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdaptiveWinnerStaysTournament.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveWinnerStaysTournament.hpp.html
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline double adaptive_winner_stays_tournament(const std::vector<std::vector<double>> &p,
                                               std::size_t target) {
    auto n = p.size();
    if (!n || n > 18 || target >= n)
        throw std::invalid_argument("tournament size");
    for (const auto &v : p)
        if (v.size() != n)
            throw std::invalid_argument("matrix");
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < i; ++j)
            if (!(p[i][j] >= 0 && p[i][j] <= 1 && p[j][i] >= 0 && p[j][i] <= 1 &&
                  std::abs(p[i][j] + p[j][i] - 1) <= 1e-9))
                throw std::invalid_argument("probabilities");
    unsigned end = 1u << n;
    std::vector<double> d(std::size_t(end) * n);
    d[target] = 1;
    for (unsigned m = 1; m < end; ++m)
        for (std::size_t i = 0; i < n; ++i)
            if (!(m >> i & 1)) {
                double best = 0;
                for (auto s = m; s; s &= s - 1) {
                    unsigned j = std::countr_zero(s);
                    auto offset = std::size_t(m ^ (1u << j)) * n;
                    best = std::max(best, p[i][j] * d[offset + i] + p[j][i] * d[offset + j]);
                }
                d[std::size_t(m) * n + i] = best;
            }
    double best = 0;
    for (std::size_t i = 0; i < n; ++i)
        best = std::max(best, d[std::size_t((end - 1) ^ (1u << i)) * n + i]);
    return best;
}
} // namespace eez::daily
