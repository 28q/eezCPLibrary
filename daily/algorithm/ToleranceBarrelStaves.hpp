#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToleranceBarrelStaves.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ToleranceBarrelStaves.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> tolerance_barrel_staves(std::span<const std::uint32_t> a, std::size_t k,
                                                            std::uint64_t tol) {
    if (!k || a.size() % k || a.size() > 1000000)
        throw std::invalid_argument("equal barrel size");
    if (a.empty())
        return 0;
    std::vector<std::uint32_t> p(a.begin(), a.end());
    std::sort(p.begin(), p.end());
    std::size_t m = 0, n = a.size() / k;
    while (m < p.size() && std::uint64_t(p[m] - p[0]) <= tol)
        ++m;
    if (m < n)
        return std::nullopt;
    std::uint64_t sum = 0;
    for (std::size_t j = 0; j < n; ++j)
        sum += p[std::min(j * k, m - n + j)];
    return sum;
}
} // namespace eez::daily
