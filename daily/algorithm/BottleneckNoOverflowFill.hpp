#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckNoOverflowFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckNoOverflowFill.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BottleneckFill {
    std::uint32_t numerator, denominator;
    std::vector<std::size_t> assignment;
};
inline std::optional<BottleneckFill> bottleneck_no_overflow_fill(std::span<const std::uint32_t> amounts,
                                                                 std::span<const std::uint32_t> capacities) {
    using U = std::uint64_t;
    auto n = amounts.size();
    if (capacities.size() != n)
        throw std::invalid_argument("fill size");
    std::vector<std::size_t> a(n), c(n);
    std::iota(a.begin(), a.end(), std::size_t{});
    std::iota(c.begin(), c.end(), std::size_t{});
    for (auto v : capacities)
        if (!v)
            throw std::invalid_argument("zero capacity");
    std::sort(a.begin(), a.end(), [&](auto i, auto j) { return amounts[i] < amounts[j]; });
    std::sort(c.begin(), c.end(), [&](auto i, auto j) { return capacities[i] < capacities[j]; });
    BottleneckFill z{1, 1, std::vector<std::size_t>(n)};
    for (std::size_t k = 0; k < n; ++k) {
        auto x = amounts[a[k]], y = capacities[c[k]];
        if (x > y)
            return std::nullopt;
        z.assignment[a[k]] = c[k];
        if (U(x) * z.denominator < U(y) * z.numerator) {
            auto g = std::gcd(x, y);
            z.numerator = x / g;
            z.denominator = y / g;
        }
    }
    return z;
}
} // namespace eez::daily
