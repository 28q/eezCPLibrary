#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomeJumpExcursion.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/HomeJumpExcursion.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// Nonnegative road; fixed forward/backward strides, no two backwards in a row.
inline std::optional<int> home_jump_excursion(int forward, int back, int goal,
                                              std::span<const int> forbidden,
                                              std::size_t budget = 3000000) {
    using namespace transport_detail;
    check(forward > 0 && back > 0 && goal >= 0);
    int mx = goal;
    for (int v : forbidden) {
        check(v >= 0);
        mx = std::max(mx, v);
    }
    std::int64_t cap = std::int64_t(mx) + forward + back;
    if (cap >= (std::numeric_limits<int>::max() / 2) - 1 || std::uint64_t(cap + 1) > budget)
        throw std::length_error("home jump state budget");
    std::vector<bool> bad(std::size_t(cap) + 1);
    for (int v : forbidden)
        bad[v] = true;
    if (bad[0] || bad[goal])
        return std::nullopt;
    int top = int(cap);
    std::vector<int> d(std::size_t(top + 1) * 2, -1), q { 0 };
    d[0] = 0;
    for (std::size_t i = 0; i < q.size(); ++i) {
        int s = q[i], x = s / 2;
        if (x == goal)
            return d[s];
        auto visit = [&](int j, int b) {
            int t = 2 * j + b;
            if (!bad[j] && d[t] < 0) {
                d[t] = d[s] + 1;
                q.push_back(t);
            }
        };
        if (x <= top - forward)
            visit(x + forward, 0);
        if (!(s & 1) && x >= back)
            visit(x - back, 1);
    }
    return std::nullopt;
}
} // namespace eez::daily
