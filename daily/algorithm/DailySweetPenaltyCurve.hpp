#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySweetPenaltyCurve.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailySweetPenaltyCurve.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t> daily_sweet_penalty_curve(std::span<const std::uint32_t> a, std::size_t m) {
    if (!m)
        throw std::invalid_argument("positive daily capacity");
    using U = std::uint64_t;
    constexpr U top = std::numeric_limits<U>::max();
    std::vector<std::uint32_t> p(a.begin(), a.end());
    std::sort(p.begin(), p.end());
    std::vector<U> z(a.size() + 1);
    U sum = 0;
    for (std::size_t k = 1; k <= p.size(); ++k) {
        if (p[k - 1] > top - sum)
            throw std::overflow_error("prefix sum");
        sum += p[k - 1];
        U prev = k > m ? z[k - m] : 0;
        if (prev > top - sum)
            throw std::overflow_error("daily score");
        z[k] = sum + prev;
    }
    return z;
}
} // namespace eez::daily
