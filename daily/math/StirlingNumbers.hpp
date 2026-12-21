#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/StirlingNumbers.hpp
// https://28q.github.io/eezCPLibrary/daily/math/StirlingNumbers.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

enum class StirlingKind { unsigned_first, signed_first, second };

// Computes entries 0..min(n,max_k) of a single Stirling row.
template<class T>
std::vector<T> stirling_row(std::size_t n, std::size_t max_k, StirlingKind kind,
                            const T& zero, const T& one) {
    if (n == std::numeric_limits<std::size_t>::max())
        throw std::length_error("Stirling row size overflows");
    const auto kmax = std::min(n, max_k);
    std::vector<T> row(kmax+1, zero);
    row[0] = one;
    T previous=zero, top=zero;
    for (std::size_t i=1; i<=n; ++i) {
        if (i<=kmax) top=top+one;
        T j_ring=top;
        for (auto j=std::min(i,kmax); j>0; --j) {
            if (kind == StirlingKind::second) row[j] = row[j-1]+j_ring*row[j];
            else if (kind == StirlingKind::signed_first) row[j] = row[j-1]-previous*row[j];
            else row[j] = row[j-1]+previous*row[j];
            j_ring=j_ring-one;
        }
        row[0]=zero;
        previous=previous+one;
    }
    return row;
}

} // namespace eez::daily
