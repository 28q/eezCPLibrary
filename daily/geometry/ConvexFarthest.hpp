#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexFarthest.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexFarthest.hpp.html
#include "../algorithm/Smawk.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ConvexFarthestPoint { std::int64_t x, y; };

inline std::vector<std::size_t> convex_farthest_vertices(std::span<const ConvexFarthestPoint> points) {
    using Size = std::size_t;
    using I = __int128_t;
    using U = __uint128_t;
    const Size n = points.size();
    if (n == 0) return {};
    if (n == 1) return {0};
    if (n == 2) return {1, 0};
    if (n > std::numeric_limits<Size>::max() / 2 + 1)
        throw std::length_error("too many convex polygon vertices");

    // Two full 64-bit coordinate differences can require 129 bits after squaring and adding.
    const auto distance = [&](Size i, Size j) {
        const auto a = points[i], b = points[j < n ? j : j - n];
        const I dx = I(a.x) - b.x, dy = I(a.y) - b.y;
        const U x = dx < 0 ? U(-dx) : U(dx), y = dy < 0 ? U(-dy) : U(dy);
        const U xx = x * x, total = xx + y * y;
        return std::pair<bool, U>{total < xx, total};
    };
    auto ans = smawk(n, n + (n - 1), [&](Size i, Size a, Size b) {
        const bool va = a > i && a - i < n, vb = b > i && b - i < n;
        if (va != vb) return va;
        if (va) return distance(i, a) > distance(i, b);
        // Left padding decreases in later rows; right padding stays at -1.
        const I x = a <= i ? I(a) - I(i) : -1, y = b <= i ? I(b) - I(i) : -1;
        return x > y;
    });
    for (Size& j : ans) if (j >= n) j -= n;
    return ans;
}

} // namespace eez::daily
