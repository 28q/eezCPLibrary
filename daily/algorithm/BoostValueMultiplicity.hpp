#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostValueMultiplicity.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostValueMultiplicity.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace largest_increment_multiplicity_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace largest_increment_multiplicity_detail

inline std::uint64_t largest_increment_multiplicity(std::span<const std::uint32_t> p,
                                                    std::uint64_t budget) {
    using namespace largest_increment_multiplicity_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U acc = 0, best = 0;
    std::size_t left = 0;
    for (std::size_t j = 0; j < a.size(); ++j) {
        acc += a[j];
        while (U(a[j]) * (j - left + 1) - acc > budget)
            acc -= a[left++];
        best = std::max<U>(best, j - left + 1);
    }
    return best;
}
} // namespace eez::daily
