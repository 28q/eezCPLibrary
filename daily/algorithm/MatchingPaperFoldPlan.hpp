#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingPaperFoldPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingPaperFoldPlan.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct PaperFold {
    bool row, drop_low;
    int crease;
}; // crease before line index in original coordinates
enum class FoldVerdict { solved, impossible, axis_limit };
struct PaperPlan {
    FoldVerdict verdict;
    std::vector<PaperFold> folds;
};
// Fold the shorter side onto the longer (either if tied); overlapping printed cells must match.
inline PaperPlan matching_paper_fold_plan(const Matrix &p, const Matrix &q, int max_axis = 120) {
    if (max_axis < 0 || max_axis > 1000)
        throw std::invalid_argument("invalid max_axis");
    auto [h, w] = detail::shape(p);
    auto [a, b] = detail::shape(q);
    if (p == q)
        return {FoldVerdict::solved, {}};
    if (!h || !w || !a || !b || a > h || b > w)
        return {FoldVerdict::impossible, {}};
    if (h > max_axis || w > max_axis)
        return {FoldVerdict::axis_limit, {}};
    struct Parent {
        int l = -1, r = -1;
    };
    using Table = std::vector<std::vector<Parent>>;
    auto axis = [&](bool row, int n, int other) {
        auto equal = [&](int i, int j) {
            for (int k = 0; k < other; ++k)
                if ((row ? p[i][k] : p[k][i]) != (row ? p[j][k] : p[k][j]))
                    return false;
            return true;
        };
        std::vector<int> radius(n);
        for (int k = 1; k < n; ++k)
            while (radius[k] < std::min(k, n - k) && equal(k - 1 - radius[k], k + radius[k]))
                ++radius[k];
        Table par(n + 1, std::vector<Parent>(n + 1));
        par[0][n] = {0, n};
        for (int len = n; len >= 2; --len)
            for (int l = 0; l <= n - len; ++l) {
                int r = l + len;
                if (par[l][r].l < 0)
                    continue;
                for (int k = l + 1; k < r; ++k) {
                    int low = k - l, high = r - k;
                    if (radius[k] < std::min(low, high))
                        continue;
                    if (low <= high && par[k][r].l < 0)
                        par[k][r] = {l, r};
                    if (high <= low && par[l][k].l < 0)
                        par[l][k] = {l, r};
                }
            }
        return par;
    };
    auto ro = axis(true, h, w), co = axis(false, w, h);
    for (int t = 0; t <= h - a; ++t)
        if (ro[t][t + a].l >= 0)
            for (int l = 0; l <= w - b; ++l)
                if (co[l][l + b].l >= 0) {
                    bool match = true;
                    for (int i = 0; i < a && match; ++i)
                        for (int j = 0; j < b; ++j)
                            if (p[t + i][l + j] != q[i][j]) {
                                match = false;
                                break;
                            }
                    if (!match)
                        continue;
                    PaperPlan ans{FoldVerdict::solved, {}};
                    auto append = [&](const Table &tab, int x, int y, bool row, int n) {
                        std::vector<PaperFold> v;
                        while (x != 0 || y != n) {
                            auto prev = tab[x][y];
                            bool lo = prev.l != x;
                            v.push_back({row, lo, lo ? x : y});
                            x = prev.l;
                            y = prev.r;
                        }
                        ans.folds.insert(ans.folds.end(), v.rbegin(), v.rend());
                    };
                    append(ro, t, t + a, true, h);
                    append(co, l, l + b, false, w);
                    return ans;
                }
    return {FoldVerdict::impossible, {}};
}
} // namespace eez::daily::board
