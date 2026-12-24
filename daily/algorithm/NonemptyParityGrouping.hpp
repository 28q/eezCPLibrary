#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptyParityGrouping.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyParityGrouping.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace prescribed_parity_groups_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace prescribed_parity_groups_detail
inline bool prescribed_parity_groups(std::span<const std::uint32_t> a, std::uint32_t odd_groups,
                                     std::uint32_t even_groups) {
    using namespace prescribed_parity_groups_detail;

    check(a.size());
    if (!odd_groups && !even_groups)
        return a.empty();
    U odds = 0;
    for (auto x : a)
        odds += x % 2;
    if (odds < odd_groups || (odds - odd_groups) % 2)
        return false;
    return even_groups <= a.size() - odds + (odds - odd_groups) / 2;
}
} // namespace eez::daily
