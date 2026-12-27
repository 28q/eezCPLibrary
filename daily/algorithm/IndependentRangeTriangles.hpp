#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRangeTriangles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeTriangles.hpp.html
#include <array>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::uint64_t independent_range_triangles(std::array<std::pair<int, int>, 3> r) {
    using S = std::int64_t;
    S total = 1;
    for (auto [l, h] : r) {
        if (l < 1 || h < l || h > 1000000)
            throw std::invalid_argument("invalid positive side interval");
        total *= h - l + 1;
    }
    auto f = [](S t) -> S { return t < 0 ? 0 : (t + 1) * (t + 2) * (t + 3) / 6; };
    for (unsigned i = 0; i < 3; ++i) {
        auto [x, X] = r[(i + 1) % 3];
        auto [y, Y] = r[(i + 2) % 3];
        auto cum = [&](S z) {
            z -= x + y;
            S dx = X - x + 1, dy = Y - y + 1;
            return f(z) - f(z - dx) - f(z - dy) + f(z - dx - dy);
        };
        total -= cum(r[i].second) - cum(r[i].first - 1);
    }
    return static_cast<std::uint64_t>(total);
}
} // namespace eez::daily
