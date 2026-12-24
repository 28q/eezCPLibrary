#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplaceByWholeBagSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReplaceByWholeBagSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace whole_sum_build_moves_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace whole_sum_build_moves_detail
inline std::optional<std::uint64_t> whole_sum_build_moves(std::span<const std::uint32_t> p) {
    using namespace whole_sum_build_moves_detail;

    check(p.size());
    std::vector<U> a;
    U sum = 0, moves = 0;
    for (U x : p) {
        if (!x)
            return std::nullopt;
        a.push_back(x);
        sum += x;
    }
    if (a.empty())
        return 0;
    if (a.size() == 1)
        return a[0] == 1 ? std::optional<std::uint64_t>{0} : std::optional<std::uint64_t>{};
    std::make_heap(a.begin(), a.end());
    while (a.front() > 1) {
        U x = a.front(), s = sum - x;
        if (x <= s)
            return std::nullopt;
        U n = (x - 1) / s, drop = n * s;
        std::pop_heap(a.begin(), a.end());
        a.back() = x - drop;
        sum -= drop;
        moves += n;
        std::push_heap(a.begin(), a.end());
    }
    return moves;
}
} // namespace eez::daily
