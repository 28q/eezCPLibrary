#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BareissDeterminant.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BareissDeterminant.hpp.html

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Exact integer determinant; intermediate multiply/subtract must fit T.
template<class T>
T bareiss_determinant(std::vector<std::vector<T>> a) {
    const auto n = a.size();
    for (const auto& row : a)
        if (row.size() != n) throw std::invalid_argument("determinant needs square matrix");
    if (!n) return T{1};
    bool negate = false;
    T previous{1};
    for (std::size_t k = 0; k + 1 < n; ++k) {
        auto p = k;
        while (p < n && a[p][k] == T{}) ++p;
        if (p == n) return T{};
        if (p != k) {
            std::swap(a[p], a[k]);
            negate = !negate;
        }
        const T pivot = a[k][k];
        for (std::size_t i = k + 1; i < n; ++i) {
            for (std::size_t j = k + 1; j < n; ++j)
                a[i][j] = (a[i][j] * pivot - a[i][k] * a[k][j]) / previous;
            a[i][k] = T{};
        }
        previous = pivot;
    }
    return negate ? T{} - a.back().back() : a.back().back();
}

}  // namespace eez::daily
