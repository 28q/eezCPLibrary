#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubsetZeta.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html
#include <bit>
#include <cassert>
#include <cstddef>
#include <vector>

namespace eez::daily {
// When superset is false, collect from subsets; otherwise collect from supersets.
template<class T>
void subset_zeta(std::vector<T>& a, bool superset = false) {
    assert(std::has_single_bit(a.size()));
    for (std::size_t bit = 1; bit < a.size(); bit <<= 1)
        for (std::size_t j = 0; j < a.size(); j += bit * 2)
            for (std::size_t k = j; k < j + bit; ++k)
                if (superset) a[k] += a[k + bit];
                else a[k + bit] += a[k];
}

template<class T>
void subset_mobius(std::vector<T>& a, bool superset = false) {
    assert(std::has_single_bit(a.size()));
    for (std::size_t bit = 1; bit < a.size(); bit <<= 1)
        for (std::size_t j = 0; j < a.size(); j += bit * 2)
            for (std::size_t k = j; k < j + bit; ++k)
                if (superset) a[k] -= a[k + bit];
                else a[k + bit] -= a[k];
}
} // namespace eez::daily
