#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedBufferResizing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBufferResizing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BufferCapacityRun {
    int left, right, capacity;
};
struct BufferResizingPlan {
    std::int64_t waste;
    std::vector<BufferCapacityRun> runs;
};
// Use at most k changes after initial capacity; each request must fit.
inline std::optional<BufferResizingPlan> budgeted_buffer_resizing(std::span<const int> p, int k,
                                                                  int limit = 600) {
    if (k < 0)
        return std::nullopt;
    for (int x : p)
        if (x < 0)
            return std::nullopt;
    if (limit < 0 || p.size() > std::size_t(std::min(limit, 2000)))
        throw std::length_error("resizing DP limit");
    const int n = int(p.size());
    if (!n)
        return BufferResizingPlan{0, {}};
    const int groups = std::min(k, n - 1) + 1;
    constexpr auto inf = std::numeric_limits<std::int64_t>::max();
    std::vector<std::int64_t> prev(n + 1, inf), next(n + 1);
    prev[0] = 0;
    std::vector<std::vector<int>> cut(groups + 1, std::vector<int>(n + 1, -1));
    for (int g = 1; g <= groups; ++g) {
        std::fill(next.begin(), next.end(), inf);
        for (int r = g; r <= n; ++r) {
            int maximum = 0;
            std::int64_t sum = 0;
            for (int l = r - 1; l >= g - 1; --l) {
                maximum = std::max(maximum, p[l]);
                sum += p[l];
                if (prev[l] == inf)
                    continue;
                auto val = prev[l] + std::int64_t(maximum) * (r - l) - sum;
                if (val < next[r]) {
                    next[r] = val;
                    cut[g][r] = l;
                }
            }
        }
        prev.swap(next);
    }
    BufferResizingPlan out{prev[n], {}};
    int r = n;
    for (int g = groups; g; --g) {
        const int l = cut[g][r];
        out.runs.push_back({l, r, *std::max_element(p.begin() + l, p.begin() + r)});
        r = l;
    }
    std::reverse(out.runs.begin(), out.runs.end());
    return out;
}
} // namespace eez::daily
