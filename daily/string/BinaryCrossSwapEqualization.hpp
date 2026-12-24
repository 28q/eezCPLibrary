#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryCrossSwapEqualization.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BinaryCrossSwapEqualization.hpp.html
#include <array>
#include <cstddef>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
namespace binary_cross_swap_detail {
template<class Emit>
inline std::optional<std::size_t> solve(std::string_view top, std::string_view bottom,
                                       char a, char b, Emit emit) {
    const std::size_t n = top.size();
    if (n != bottom.size() || a == b) return std::nullopt;
    std::array<std::size_t, 2> pending{n, n};
    std::size_t cost = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const char x = top[i], y = bottom[i];
        if ((x != a && x != b) || (y != a && y != b)) return std::nullopt;
        if (x == y) continue;
        auto& first = pending[x == b];
        if (first == n) first = i;
        else {
            // Equal mismatch orientations are both fixed by one cross swap.
            emit(first, i); ++cost;
            first = n;
        }
    }
    if ((pending[0] == n) != (pending[1] == n)) return std::nullopt;
    if (pending[0] != n) {
        // The same column is legal: reverse its mismatch orientation first.
        emit(pending[0], pending[0]);
        emit(pending[0], pending[1]);
        cost += 2;
    }
    return cost;
}
} // namespace binary_cross_swap_detail

// One operation is swap(top[i], bottom[j]), i and j may coincide.
// Return the fewest swaps until the two strings coincide, not a swap distance to bottom.
inline std::optional<std::size_t> binary_cross_swap_equalization_count(
        std::string_view top, std::string_view bottom, char a = '0', char b = '1') {
    return binary_cross_swap_detail::solve(top, bottom, a, b, [](std::size_t, std::size_t) {});
}

// Replay each pair (i,j) by swapping top[i] and bottom[j] in the CURRENT strings.
inline std::optional<std::vector<std::pair<std::size_t, std::size_t>>> binary_cross_swap_equalization_plan(
        std::string_view top, std::string_view bottom, char a = '0', char b = '1') {
    const auto count = binary_cross_swap_equalization_count(top, bottom, a, b);
    if (!count) return std::nullopt;
    std::vector<std::pair<std::size_t, std::size_t>> ops;
    if (*count != 0) {
        ops.reserve(*count);
        binary_cross_swap_detail::solve(top, bottom, a, b,
            [&](std::size_t i, std::size_t j) { ops.emplace_back(i, j); });
    }
    return ops;
}
} // namespace eez::daily
