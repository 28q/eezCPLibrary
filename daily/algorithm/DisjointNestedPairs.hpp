#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointNestedPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNestedPairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_nested_pairs_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_nested_pairs_detail
inline std::uint64_t maximum_nested_pairs(std::span<const std::uint32_t> p, std::uint32_t r) {
    using namespace maximum_nested_pairs_detail;

    check(p.size());
    if (!r)
        throw std::invalid_argument("positive ratio required");
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    std::size_t i = 0;
    for (std::size_t j = (a.size() + 1) / 2; j < a.size() && i < a.size() / 2; ++j)
        if (U(r) * a[i] <= a[j])
            ++i;
    return i;
}
} // namespace eez::daily
