#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicSumPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSumPairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <iterator>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace maximum_dyadic_sum_pairs_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_dyadic_sum_pairs_detail

inline std::uint64_t maximum_dyadic_sum_pairs(std::span<const std::uint32_t> p) {
    using namespace maximum_dyadic_sum_pairs_detail;
    check(p.size());
    std::map<U, U> f;
    for (U x : p) {
        if (!x)
            throw std::invalid_argument("zero is not a positive item");
        ++f[x];
    }
    U pairs = 0;
    while (!f.empty()) {
        auto it = std::prev(f.end());
        const auto [x, c] = *it;
        f.erase(it);
        U s = 1;
        while (s <= x)
            s *= 2;
        U y = s - x;
        if (y == x)
            pairs += c / 2;
        else {
            auto jt = f.find(y);
            if (jt != f.end()) {
                U b = std::min(c, jt->second);
                pairs += b;
                jt->second -= b;
                if (!jt->second)
                    f.erase(jt);
            }
        }
    }
    return pairs;
}
} // namespace eez::daily
