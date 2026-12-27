#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAverageCardinalityWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestAverageCardinalityWindow.hpp.html
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BestAverageCount {
    std::int64_t numerator;
    std::uint64_t denominator, ways;
};
inline BestAverageCount best_average_cardinality_window(std::vector<std::int64_t> v, unsigned a, unsigned b) {
    using U = std::uint64_t;
    if (!a || a > b || b > v.size() || v.size() > 50)
        throw std::invalid_argument("1<=a<=b<=n<=50");
    for (auto x : v)
        if (x < -1000000000000000LL || x > 1000000000000000LL)
            throw std::out_of_range("value bound");
    std::sort(v.rbegin(), v.rend());
    std::int64_t sum = std::accumulate(v.begin(), v.begin() + a, std::int64_t(0)),
                 g = std::gcd(sum, std::int64_t(a));
    auto x = v[a - 1];
    auto total = static_cast<unsigned>(std::count(v.begin(), v.end(), x)),
         take = static_cast<unsigned>(std::count(v.begin(), v.begin() + a, x));
    std::vector<U> comb(total + 1);
    comb[0] = 1;
    for (unsigned i = 1; i <= total; ++i)
        for (unsigned j = i; j; --j)
            comb[j] += comb[j - 1];
    U ways = comb[take];
    if (v[0] == x)
        for (unsigned h = a + 1; h <= std::min(total, b); ++h)
            ways += comb[h];
    return {sum / g, U(a / g), ways};
}
} // namespace eez::daily
