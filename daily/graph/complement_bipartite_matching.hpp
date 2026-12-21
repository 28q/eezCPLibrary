#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/complement_bipartite_matching.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/complement_bipartite_matching.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ComplementBipartiteMatching {
    int size = 0;
    std::vector<int> left, right; // partner on the other side, or -1
};

// Every pair of left/right vertices is allowed, except the listed pairs.
// Duplicate forbidden pairs have no effect.
inline ComplementBipartiteMatching complement_bipartite_matching(
    int l, int r, const std::vector<std::pair<int, int>>& forbidden) {
    if (l < 0 || r < 0) throw std::invalid_argument("negative side size");
    std::vector<std::vector<int>> blocked(l);
    for (auto [u, v] : forbidden) {
        if (u < 0 || u >= l || v < 0 || v >= r) throw std::out_of_range("forbidden endpoint");
        blocked[u].push_back(v);
    }
    for (auto& row : blocked) {
        std::sort(row.begin(), row.end());
        row.erase(std::unique(row.begin(), row.end()), row.end());
    }
    ComplementBipartiteMatching ans{0, std::vector<int>(l, -1), std::vector<int>(r, -1)};
    if (!l || !r) return ans;
    std::vector<int> next(r), dl(l), dr(r), queue;
    queue.reserve(l);

    // Find and erase the next allowed right vertex from an ordered list.
    // Each left vertex has its own cursors, suspended across deeper DFS levels.
    auto take = [&](int u, int& head, int& prev, std::size_t& at) {
        const auto& row = blocked[u];
        for (;;) {
            int& link = prev < 0 ? head : next[prev];
            const int v = link;
            if (v < 0) return -1;
            while (at < row.size() && row[at] < v) ++at;
            if (at < row.size() && row[at] == v) prev = v;
            else {
                link = next[v];
                return v;
            }
        }
    };

    struct Frame { int u, prev = -1, pick = -1; std::size_t at = 0; };
    std::vector<Frame> stack;
    std::vector<std::pair<int, int>> changes;
    for (;;) {
        // BFS using one list of right vertices whose layer is still unknown.
        std::fill(dl.begin(), dl.end(), -1);
        std::fill(dr.begin(), dr.end(), -1);
        std::iota(next.begin(), next.end(), 1);
        next.back() = -1;
        int unseen = 0, last = -1;
        queue.clear();
        for (int u = 0; u < l; ++u) if (ans.left[u] < 0) {
            dl[u] = 0;
            queue.push_back(u);
        }
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const int u = queue[i], d = dl[u];
            if (last >= 0 && d > last) break;
            int prev = -1;
            std::size_t at = 0;
            for (int v; (v = take(u, unseen, prev, at)) >= 0;) {
                dr[v] = d;
                const int w = ans.right[v];
                if (w < 0) last = d;
                else if (dl[w] < 0 && last < 0) {
                    dl[w] = d + 1;
                    queue.push_back(w);
                }
            }
        }
        if (last < 0) return ans;

        // One consumable list per layer. The matching stays frozen throughout
        // DFS, so a matched right vertex has a unique successor on the left.
        std::vector<int> head(std::size_t(last) + 1, -1);
        for (int v = r; v-- > 0;) {
            const int d = dr[v];
            if (d < 0 || d > last || ((d == last) != (ans.right[v] < 0))) continue;
            next[v] = head[d];
            head[d] = v;
        }
        changes.clear();
        for (int u = 0; u < l; ++u) if (ans.left[u] < 0) {
            stack.push_back({u});
            while (!stack.empty()) {
                auto& f = stack.back();
                const int v = take(f.u, head[dl[f.u]], f.prev, f.at);
                if (v < 0) {
                    stack.pop_back();
                    continue;
                }
                f.pick = v;
                // Once tried, v leads only to a dead end or a reserved path.
                if (ans.right[v] >= 0) {
                    stack.push_back({ans.right[v]});
                } else {
                    for (const auto& x : stack) changes.emplace_back(x.u, x.pick);
                    stack.clear();
                    ++ans.size;
                }
            }
        }
        for (auto [u, v] : changes) {
            ans.left[u] = v;
            ans.right[v] = u;
        }
    }
}
} // namespace eez::daily
