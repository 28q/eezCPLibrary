#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContinuousBagReplacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContinuousBagReplacement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_contiguous_value_replacements_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_contiguous_value_replacements_detail
inline std::uint64_t minimum_contiguous_value_replacements(std::span<const std::uint32_t> p) {
    using namespace minimum_contiguous_value_replacements_detail;

    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    a.erase(std::unique(a.begin(), a.end()), a.end());
    std::size_t i = 0, best = 0;
    for (std::size_t j = 0; j < a.size(); ++j) {
        while (U(a[j]) - a[i] >= p.size())
            ++i;
        best = std::max(best, j - i + 1);
    }
    return p.size() - best;
}
} // namespace eez::daily
