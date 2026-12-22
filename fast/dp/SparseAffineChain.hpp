// https://28q.github.io/eezCPLibrary/fast/dp/SparseAffineChain.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/dp/SparseAffineChain.hpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// A strict two-coordinate chain on explicit anchors. An axis gap of g skipped
// positions costs zero for g=0, otherwise open+(g-1)*extend. End gaps are free.
struct SparseAffineChain {
    using Wide = __int128_t;
    using I64 = std::int64_t;
    struct Anchor { I64 row, col, score; };
    struct Gap { I64 open, extend; };
    struct Result { Wide score; std::vector<int> anchor_ids; };

    static Result solve(std::span<const Anchor> a, Gap row, Gap col, bool restore = true) {
        if (row.open < 0 || row.extend < 0 || col.open < 0 || col.extend < 0)
            throw std::invalid_argument("negative gap parameter");
        if (a.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("too many anchors");
        const int n = static_cast<int>(a.size());
        int singleton = -1;
        bool single_row = true, single_col = true;
        for (int i = 0; i < n; ++i) {
            const auto& p = a[i];
            if (p.row < 0 || p.col < 0) throw std::invalid_argument("negative coordinate");
            single_row &= p.row == a[0].row;
            single_col &= p.col == a[0].col;
            if (p.score > (singleton < 0 ? 0 : a[singleton].score)) singleton = i;
        }
        if (singleton < 0) return {0, {}};
        if (single_row || single_col)
            return {a[singleton].score, restore ? std::vector<int>{singleton} : std::vector<int>{}};

        std::vector<int> order(n), parent(restore ? n : 0, -1);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) {
            if (a[i].row != a[j].row) return a[i].row < a[j].row;
            if (a[i].col != a[j].col) return a[i].col < a[j].col;
            return i < j;
        });
        std::vector<Wide> dp(n);
        auto cost = [](I64 d, Gap g) -> Wide {
            return d == 1 ? 0 : Wide(g.open) + Wide(d - 2) * g.extend;
        };
        auto better_tie = [](Wide s, int i, Wide t, int j) {
            return s != t ? s > t : (s > 0 && i < j);
        };
        int end = -1;
        auto save = [&](int id, Wide best, int pred) {
            dp[id] = a[id].score + best;
            if (restore) parent[id] = pred;
            if (better_tie(dp[id], id, end == -1 ? 0 : dp[end], end)) end = id;
        };
        auto relax = [&](int id, int pred, Wide& best, int& arg) {
            if (pred < 0) return;
            const Wide s = dp[pred] - cost(a[id].row - a[pred].row, row)
                                    - cost(a[id].col - a[pred].col, col);
            if (better_tie(s, pred, best, arg)) { best = s; arg = pred; }
        };

        if (n <= 40) {
            for (int pos = 0; pos < n; ++pos) {
                const int i = order[pos]; Wide best = 0; int pred = -1;
                for (int k = 0; k < pos; ++k) {
                    const int j = order[k];
                    if (dp[j] > 0 && a[j].row < a[i].row && a[j].col < a[i].col)
                        relax(i, j, best, pred);
                }
                save(i, best, pred);
            }
        } else {
            std::vector<I64> columns; columns.reserve(n);
            for (const auto& p : a) columns.push_back(p.col);
            std::sort(columns.begin(), columns.end());
            columns.erase(std::unique(columns.begin(), columns.end()), columns.end());
            std::vector<int> rank(n);
            for (int i=0; i<n; ++i)
                rank[i] = static_cast<int>(std::lower_bound(columns.begin(), columns.end(), a[i].col) - columns.begin());

            // Only positive DP values are useful as predecessors. The sum of the two
            // nonnegative coordinate products plus dp fits unsigned (not signed!) 128.
            using UWide = __uint128_t;
            std::vector<UWide> key(n);
            auto better = [&](int i, int j) {
                if (i < 0) return j;
                if (j < 0) return i;
                return key[i] != key[j] ? (key[i] > key[j] ? i : j) : std::min(i,j);
            };
            const bool linear = row.open == row.extend && col.open == col.extend;
            const std::size_t m = columns.size();
            std::vector<int> fw(m + 1, -1), old_exact(linear ? 0 : m, -1),
                prev_exact(linear ? 0 : m, -1), stamp(linear ? 0 : m, -1);
            auto insert = [&](int id) {
                if (dp[id] <= 0) return;
                if (!linear) old_exact[rank[id]] = better(old_exact[rank[id]], id);
                for (std::size_t z = static_cast<std::size_t>(rank[id])+1; z <= m; z += z & -z)
                    fw[z] = better(fw[z], id);
            };
            auto prefix = [&](int count) {
                int j = -1;
                while (count) { j = better(j,fw[count]); count &= count-1; }
                return j;
            };
            for (int lo=0, old=0, last=0; lo<n; ) {
                const I64 x = a[order[lo]].row;
                int hi = lo+1;
                while (hi<n && a[order[hi]].row==x) ++hi;
                while (old<lo && (linear || x-a[order[old]].row>=2)) insert(order[old++]);
                const bool adjacent = !linear && lo>0 && x-a[order[lo-1]].row==1;
                if (adjacent) for (int k=last; k<lo; ++k) {
                    int j=order[k], t=rank[j];
                    if (dp[j]<=0) continue;
                    if (stamp[t]!=lo) { stamp[t]=lo; prev_exact[t]=j; }
                    else prev_exact[t]=better(prev_exact[t],j);
                }
                int ptr=last, prev_prefix=-1;
                for (int k=lo; k<hi; ++k) {
                    int i=order[k], t=rank[i], pred=-1;
                    Wide best=0;
                    if (linear) relax(i,prefix(t),best,pred);
                    else {
                        const bool next_col = t>0 && a[i].col-columns[t-1]==1;
                        relax(i,prefix(t-static_cast<int>(next_col)),best,pred);
                        if (next_col) relax(i,old_exact[t-1],best,pred);
                        if (adjacent) {
                            while (ptr<lo && a[i].col-a[order[ptr]].col>=2) {
                                int j=order[ptr++];
                                if (dp[j]>0) prev_prefix=better(prev_prefix,j);
                            }
                            relax(i,prev_prefix,best,pred);
                            if (next_col && stamp[t-1]==lo) relax(i,prev_exact[t-1],best,pred);
                        }
                    }
                    save(i,best,pred);
                    if (dp[i]>0) key[i] = UWide(dp[i])+UWide(x)*UWide(row.extend)
                                                     +UWide(a[i].col)*UWide(col.extend);
                }
                last=lo; lo=hi;
            }
        }
        Result result{end<0 ? 0 : dp[end], {}};
        if (restore) {
            for (; end>=0; end=parent[end]) result.anchor_ids.push_back(end);
            std::reverse(result.anchor_ids.begin(),result.anchor_ids.end());
        }
        return result;
    }
};
} // namespace eez::fast
