#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StepMatchedBags.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StepMatchedBags.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_step_bag_moves_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_step_bag_moves_detail
inline std::optional<std::uint64_t> minimum_step_bag_moves(std::span<const std::uint32_t> p,
                                                           std::span<const std::uint32_t> q,
                                                           std::uint32_t h,
                                                           bool increase_only = false) {
    using namespace minimum_step_bag_moves_detail;

    check(p.size());
    check(q.size());
    if (p.size() != q.size())
        return std::nullopt;
    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(), q.end());
    auto less = [h](auto x, auto y) {
        if (h && x % h != y % h)
            return x % h < y % h;
        return x < y;
    };
    std::sort(a.begin(), a.end(), less);
    std::sort(b.begin(), b.end(), less);
    U steps = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        U x = a[i], y = b[i];
        if (x == y)
            continue;
        if (!h || x % h != y % h || (increase_only && x > y))
            return std::nullopt;
        steps += (x > y ? x - y : y - x) / h;
    }
    return steps;
}
} // namespace eez::daily
