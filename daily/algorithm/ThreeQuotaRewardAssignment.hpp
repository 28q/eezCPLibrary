#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeQuotaRewardAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeQuotaRewardAssignment.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t three_quota_reward_assignment(std::vector<std::array<std::int32_t, 3>> a, unsigned x,
                                                  unsigned y) {
    using I = std::int64_t;
    auto n = a.size();
    if (n > 1000000 || x > n || y > n - x)
        throw std::invalid_argument("quota");
    std::sort(a.begin(), a.end(),
              [](const auto &u, const auto &v) { return I(u[0]) - u[1] > I(v[0]) - v[1]; });
    std::vector<I> pre(n + 1), suf(n + 1);
    I base = 0;
    for (auto r : a)
        base += r[2];
    for (unsigned t = 0; t < 2; ++t) {
        std::priority_queue<I, std::vector<I>, std::greater<I>> h;
        I s = 0;
        auto k = t ? y : x;
        for (std::size_t j = 0; j < n; ++j) {
            auto i = t ? n - 1 - j : j;
            I g = I(a[i][t]) - a[i][2];
            s += g;
            h.push(g);
            if (h.size() > k) {
                s -= h.top();
                h.pop();
            }
            if (t)
                suf[i] = s;
            else
                pre[i + 1] = s;
        }
    }
    I best = std::numeric_limits<I>::min();
    for (std::size_t i = x; i <= n - y; ++i)
        best = std::max(best, pre[i] + suf[i]);
    return base + best;
}
} // namespace eez::daily
