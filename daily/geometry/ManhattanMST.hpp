#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanMST.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanMST.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

struct ManhattanPoint { std::int64_t x, y; };
struct ManhattanEdge { std::size_t from, to; __uint128_t weight; };
struct ManhattanMSTResult { __uint128_t weight = 0; std::vector<ManhattanEdge> edges; };

inline std::vector<ManhattanEdge> manhattan_mst_candidates(std::span<const ManhattanPoint> points) {
    using Wide = __int128_t;
    using Size = std::size_t;
    struct Point { Wide x, y; Size id; };
    std::vector<ManhattanEdge> edges;
    std::vector<Point> p;
    p.reserve(points.size());
    for (Size i = 0; i < points.size(); ++i) p.push_back({points[i].x, points[i].y, i});
    std::sort(p.begin(), p.end(), [](Point a, Point b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.y != b.y) return a.y < b.y;
        return a.id < b.id;
    });
    Size n = 0;
    for (const Point a : p) {
        if (n && a.x == p[n - 1].x && a.y == p[n - 1].y)
            edges.push_back({p[n - 1].id, a.id, 0});
        else p[n++] = a;
    }
    p.resize(n);
    std::vector<Wide> t(n);
    std::vector<Size> rank(n), fenwick(n + 1);
    for (int rotation = 0; rotation < 4; ++rotation) {
        for (bool strict_y : {false, true}) {
            if (strict_y)
                for (auto& a : p) std::swap(a.x, a.y);
            std::sort(p.begin(), p.end(), [](Point a, Point b) {
                if (a.y != b.y) return a.y > b.y;
                return a.x > b.x; // For equal y, descending x-y.
            });
            for (Size i = 0; i < n; ++i) t[i] = p[i].x - p[i].y;
            std::sort(t.begin(), t.end(), std::greater<Wide>());
            const auto tend = std::unique(t.begin(), t.end());
            const Size ranks = tend - t.begin();
            for (Size i = 0; i < n; ++i)
                rank[i] = 1 + (std::lower_bound(t.begin(), tend, p[i].x - p[i].y,
                                                std::greater<Wide>()) - t.begin());
            std::fill(fenwick.begin(), fenwick.end(), n);
            const auto sum = [&](Size i) { return p[i].x + p[i].y; };
            const auto better = [&](Size a, Size b) {
                return a != n && (b == n || sum(a) < sum(b) ||
                                  (sum(a) == sum(b) && p[a].id < p[b].id));
            };
            const auto query = [&](Size i) {
                Size best = n;
                for (Size k = rank[i] - !strict_y; k; k &= k - 1)
                    if (better(fenwick[k], best)) best = fenwick[k];
                if (best != n)
                    edges.push_back({p[i].id, p[best].id, static_cast<__uint128_t>(sum(best) - sum(i))});
            };
            const auto update = [&](Size i) {
                for (Size k = rank[i]; k <= ranks; k += k & -k)
                    if (better(i, fenwick[k])) fenwick[k] = i;
            };
            for (Size l = 0, r; l < n; l = r) {
                r = l + 1;
                if (strict_y) while (r < n && p[l].y == p[r].y) ++r;
                for (Size i = l; i < r; ++i) query(i);
                for (Size i = l; i < r; ++i) update(i);
            }
        }
        // Undo the swap, then rotate (x,y) -> (-y,x).
        for (auto& a : p) a.x = -a.x;
    }
    return edges;
}

inline ManhattanMSTResult manhattan_mst(std::span<const ManhattanPoint> points) {
    auto edges = manhattan_mst_candidates(points);
    std::sort(edges.begin(), edges.end(), [](ManhattanEdge a, ManhattanEdge b) {
        return a.weight < b.weight;
    });
    std::vector<std::size_t> parent(points.size()), size(points.size(), 1);
    std::iota(parent.begin(), parent.end(), std::size_t{0});
    const auto find = [&](std::size_t x) {
        while (x != parent[x]) x = parent[x] = parent[parent[x]];
        return x;
    };
    ManhattanMSTResult result;
    for (const auto e : edges) {
        auto a = find(e.from), b = find(e.to);
        if (a == b) continue;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        result.weight += e.weight;
        result.edges.push_back(e);
        if (result.edges.size() + 1 == points.size()) break;
    }
    return result;
}

} // namespace eez::daily
