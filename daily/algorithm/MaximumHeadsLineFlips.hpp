#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumHeadsLineFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumHeadsLineFlips.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct HeadsLinePlan {
    int heads;
    std::vector<int> rows, columns;
};
inline std::optional<HeadsLinePlan> maximum_heads_line_flips(const Bits &g) {
    auto [h, w] = detail::bits(g);
    int n = std::min(h, w), k = std::max(h, w);
    if (n > 20)
        return std::nullopt;
    std::vector<int> ones(k);
    auto at = [&](int i, int j) { return (h <= w ? g[i][j] : g[j][i]) == '1'; };
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < k; ++j)
            ones[j] += at(i, j);
    int best = -1, mask = 0;
    for (int m = 0; m < (1 << n); ++m) {
        int gray = m ^ (m >> 1);
        if (m) {
            int bit = std::countr_zero(static_cast<unsigned>(m)), sign = (gray >> bit & 1) ? 1 : -1;
            for (int j = 0; j < k; ++j)
                ones[j] += sign * (at(bit, j) ? -1 : 1);
        }
        int score = 0;
        for (int x : ones)
            score += std::max(x, n - x);
        if (score > best) {
            best = score;
            mask = gray;
        }
    }
    HeadsLinePlan plan{best, {}, {}};
    auto &short_flip = h <= w ? plan.rows : plan.columns, &long_flip = h <= w ? plan.columns : plan.rows;
    for (int i = 0; i < n; ++i)
        if (mask >> i & 1)
            short_flip.push_back(i);
    for (int j = 0; j < k; ++j) {
        int cnt = 0;
        for (int i = 0; i < n; ++i)
            cnt += at(i, j) ^ (mask >> i & 1);
        if (cnt < n - cnt)
            long_flip.push_back(j);
    }
    return plan;
}
} // namespace eez::daily::board
