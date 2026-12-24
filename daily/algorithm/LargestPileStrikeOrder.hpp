#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestPileStrikeOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileStrikeOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace largest_pile_elimination_order_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace largest_pile_elimination_order_detail
inline std::vector<std::size_t> largest_pile_elimination_order(std::span<const std::uint32_t> a,
                                                               std::uint32_t k) {
    using namespace largest_pile_elimination_order_detail;

    check(a.size());
    if (!k)
        throw std::invalid_argument("zero strike");
    std::vector<std::size_t> order;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i])
            order.push_back(i);
    std::sort(order.begin(), order.end(), [&](auto i, auto j) {
        auto x = (a[i] - 1) % k, y = (a[j] - 1) % k;
        return x != y ? x > y : i < j;
    });
    return order;
}
} // namespace eez::daily
