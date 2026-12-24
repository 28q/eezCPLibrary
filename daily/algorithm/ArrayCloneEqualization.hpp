#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrayCloneEqualization.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrayCloneEqualization.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace clone_and_swap_equalization_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace clone_and_swap_equalization_detail
inline std::uint64_t clone_and_swap_equalization(std::span<const std::uint32_t> a) {
    using namespace clone_and_swap_equalization_detail;

    check(a.size());
    if (a.empty())
        return 0;
    std::map<std::uint32_t, U> f;
    U top = 0;
    for (auto x : a)
        top = std::max(top, ++f[x]);
    U moves = a.size() - top;
    while (top < a.size()) {
        top *= 2;
        ++moves;
    }
    return moves;
}
} // namespace eez::daily
