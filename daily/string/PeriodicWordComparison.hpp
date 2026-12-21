#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PeriodicWordComparison.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PeriodicWordComparison.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string_view>

namespace eez::daily {

struct PeriodicWordComparison { std::uint64_t lcp; int order; };

// Compare a repeated copies_a times with b repeated copies_b times, without expansion.
inline PeriodicWordComparison compare_periodic_words(std::string_view a, std::uint64_t copies_a,
                                                       std::string_view b, std::uint64_t copies_b) {
    constexpr auto max = std::numeric_limits<std::uint64_t>::max();
    const auto length = [&](std::size_t n, std::uint64_t k) -> std::uint64_t {
        if (k && n > max / k) throw std::length_error("periodic word length exceeds uint64_t");
        return std::uint64_t(n) * k;
    };
    const auto n = length(a.size(), copies_a), m = length(b.size(), copies_b);
    const auto smaller = std::min(n, m);
    if (!smaller || a == b) return {smaller, (n > m) - (n < m)};
    const auto p = std::uint64_t(a.size()), q = std::uint64_t(b.size());
    const auto effective = p - std::gcd(p, q);
    // Fine-Wilf: at this many equal symbols the two infinite periodic words coincide.
    const auto limit = effective > max - q ? smaller : std::min(smaller, effective + q);
    std::size_t i = 0, j = 0;
    for (std::uint64_t k = 0; k < limit; ++k) {
        const auto x = static_cast<unsigned char>(a[i]), y = static_cast<unsigned char>(b[j]);
        if (x != y) return {k, x < y ? -1 : 1};
        if (++i == a.size()) i = 0;
        if (++j == b.size()) j = 0;
    }
    return {smaller, (n > m) - (n < m)};
}

} // namespace eez::daily
