#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSumEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSumEdits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_dice_sum_edits_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_dice_sum_edits_detail
inline std::optional<std::uint64_t> minimum_dice_sum_edits(std::span<const std::uint32_t> p,
                                                           std::span<const std::uint32_t> q,
                                                           std::uint32_t faces) {
    using namespace minimum_dice_sum_edits_detail;

    check(p.size());
    check(q.size());
    if (!faces)
        return std::nullopt;
    U a = 0, b = 0;
    for (auto x : p) {
        if (!x || x > faces)
            return std::nullopt;
        a += x;
    }
    for (auto x : q) {
        if (!x || x > faces)
            return std::nullopt;
        b += x;
    }
    if (a > b) {
        std::swap(p, q);
        std::swap(a, b);
    }
    if (a == b)
        return 0;
    std::vector<std::uint32_t> gains;
    for (auto x : p)
        gains.push_back(faces - x);
    for (auto x : q)
        gains.push_back(x - 1);
    std::sort(gains.rbegin(), gains.rend());
    U need = b - a, n = 0;
    for (U x : gains) {
        ++n;
        if (x >= need)
            return n;
        need -= x;
    }
    return std::nullopt;
}
} // namespace eez::daily
