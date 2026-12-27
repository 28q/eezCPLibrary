#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalCupAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalCupAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ProportionalCupPlan {
    std::uint64_t numerator, denominator;
    std::vector<std::size_t> cup;
};
inline ProportionalCupPlan proportional_cup_allocation(std::span<const std::uint32_t> ratio,
                                                       std::span<const std::uint32_t> cap,
                                                       std::uint32_t stock) {
    using U = std::uint64_t;
    auto n = ratio.size();
    if (!n || n != cap.size() || n > 100000 || stock > 1000000000)
        throw std::invalid_argument("cup dimensions");
    U total = 0;
    std::vector<std::size_t> r(n), c(n);
    for (std::size_t i = 0; i < n; ++i) {
        if (!ratio[i] || cap[i] > 1000000000)
            throw std::out_of_range("ratio or capacity");
        total += ratio[i];
        r[i] = c[i] = i;
    }
    if (total > 1000000000)
        throw std::out_of_range("ratio sum");
    std::sort(r.begin(), r.end(), [&](auto i, auto j) { return ratio[i] < ratio[j]; });
    std::sort(c.begin(), c.end(), [&](auto i, auto j) { return cap[i] < cap[j]; });
    ProportionalCupPlan z{stock, total, std::vector<std::size_t>(n)};
    for (std::size_t i = 0; i < n; ++i) {
        z.cup[r[i]] = c[i];
        if (U(cap[c[i]]) * z.denominator < z.numerator * ratio[r[i]]) {
            z.numerator = cap[c[i]];
            z.denominator = ratio[r[i]];
        }
    }
    auto d = std::gcd(z.numerator, z.denominator);
    z.numerator /= d;
    z.denominator /= d;
    return z;
}
} // namespace eez::daily
