#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/maximal_minors.hpp
// https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// m x (m+1) over a field: entry j = (-1)^(m+j) det(A without column j).
template<class F>
std::vector<F> signed_maximal_minors(std::vector<std::vector<F>> a) {
    using std::size_t;
    const size_t m = a.size();
    for (const auto& row : a)
        if (row.size() != m + 1) throw std::invalid_argument("expected m x (m+1)");
    std::vector<size_t> col(m + 1);
    std::iota(col.begin(), col.end(), size_t{0});
    std::vector<F> y(m + 1, F(0));
    F det(1);
    for (size_t i = 0; i < m; ++i) {
        size_t p = i;
        while (p <= m && a[i][p] == F(0)) ++p;
        if (p > m) return y; // dependent rows: all maximal minors vanish
        if (p != i) {
            for (auto& row : a) std::swap(row[i], row[p]);
            std::swap(col[i], col[p]);
            det = F(0) - det;
        }
        det *= a[i][i];
        const F inv = a[i][i].inv();
        for (size_t j = i + 1; j <= m; ++j) a[i][j] *= inv;
        for (size_t k = i + 1; k < m; ++k)
            if (!(a[k][i] == F(0)))
                for (size_t j = i + 1; j <= m; ++j) a[k][j] -= a[k][i] * a[i][j];
    }
    // Ay = 0; the minor at the one free column fixes the scale.
    y[col[m]] = det;
    for (size_t i = m; i-- > 0;)
        for (size_t j = i + 1; j <= m; ++j) y[col[i]] -= a[i][j] * y[col[j]];
    return y;
}
} // namespace eez::daily
