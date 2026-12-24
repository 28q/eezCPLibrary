#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueSeparatedBoxes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueSeparatedBoxes.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace minimum_value_separated_boxes_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_value_separated_boxes_detail
inline std::pair<std::uint64_t, std::vector<std::size_t>>
minimum_value_separated_boxes(std::span<const std::uint32_t> a, std::uint32_t d) {
    using namespace minimum_value_separated_boxes_detail;

    check(a.size());
    std::vector<std::pair<U, std::size_t>> order;
    for (std::size_t i = 0; i < a.size(); ++i)
        order.emplace_back(a[i], i);
    std::sort(order.begin(), order.end());
    std::vector<std::pair<U, std::size_t>> active;
    std::vector<std::size_t> owner(a.size());
    std::size_t head = 0, count = 0;
    for (auto [x, i] : order) {
        std::size_t g;
        if (head < active.size() && x - active[head].first >= d)
            g = active[head++].second;
        else
            g = count++;
        owner[i] = g;
        active.emplace_back(x, g);
    }
    return {count, owner};
}
} // namespace eez::daily
