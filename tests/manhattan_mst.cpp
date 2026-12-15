#include "../daily/geometry/ManhattanMST.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::daily;
using U = __uint128_t;
using W = __int128_t;

static U dist(ManhattanPoint a, ManhattanPoint b) {
    const W dx = W(a.x) - b.x, dy = W(a.y) - b.y;
    return U(dx < 0 ? -dx : dx) + U(dy < 0 ? -dy : dy);
}

static U prim(const std::vector<ManhattanPoint>& points) {
    const auto n = points.size();
    if (!n) return 0;
    U result = 0;
    std::vector<U> cost(n, ~U(0));
    std::vector<bool> used(n);
    cost[0] = 0;
    for (std::size_t k = 0; k < n; ++k) {
        std::size_t v = n;
        for (std::size_t i = 0; i < n; ++i)
            if (!used[i] && (v == n || cost[i] < cost[v])) v = i;
        result += cost[v];
        used[v] = true;
        for (std::size_t i = 0; i < n; ++i)
            if (!used[i]) cost[i] = std::min(cost[i], dist(points[v], points[i]));
    }
    return result;
}

static void certify(const std::vector<ManhattanPoint>& p, bool threshold) {
    const auto n = p.size();
    const auto edges = manhattan_mst_candidates(p);
    const auto tree = manhattan_mst(p);
    assert(edges.size() <= 8 * n);
    assert(tree.edges.size() == (n ? n - 1 : 0));
    U cost = 0;
    std::vector<std::size_t> parent(n);
    std::iota(parent.begin(), parent.end(), std::size_t(0));
    const auto find = [&](std::size_t x) { while (parent[x] != x) x = parent[x]; return x; };
    for (auto e : tree.edges) {
        assert(e.from < n && e.to < n && e.weight == dist(p[e.from], p[e.to]));
        assert(find(e.from) != find(e.to));
        parent[find(e.from)] = find(e.to);
        cost += e.weight;
    }
    assert(cost == tree.weight && cost == prim(p));
    for (auto e : edges)
        assert(e.from < n && e.to < n && e.from != e.to && e.weight == dist(p[e.from], p[e.to]));
    if (!threshold) return;
    std::vector<U> bounds{0};
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < i; ++j) bounds.push_back(dist(p[i], p[j]));
    std::sort(bounds.begin(), bounds.end());
    bounds.erase(std::unique(bounds.begin(), bounds.end()), bounds.end());
    for (U b : bounds) {
        std::iota(parent.begin(), parent.end(), std::size_t(0));
        for (auto e : edges)
            if (e.weight <= b) parent[find(e.from)] = find(e.to);
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (dist(p[i], p[j]) <= b) assert(find(i) == find(j));
    }
}

int main() {
    std::mt19937_64 rng(448581);
    constexpr auto L = std::numeric_limits<std::int64_t>::min();
    constexpr auto H = std::numeric_limits<std::int64_t>::max();
    certify({}, true);
    certify({{L, L}, {H, H}}, true);
    certify({{L, L}, {L, H}, {H, L}, {H, H}, {0, 0}, {L, L}}, true);
    for (int t = 0; t < 5500; ++t) {
        const int n = rng() % (t < 1600 ? 15 : 61);
        std::vector<ManhattanPoint> p;
        for (int i = 0; i < n; ++i) {
            const auto x = std::int64_t(rng() % 71) - 35;
            const auto y = std::int64_t(rng() % 71) - 35;
            switch (t % 6) {
                case 0: p.push_back({x % 3, y % 3}); break;
                case 1: p.push_back({x, x}); break;
                case 2: p.push_back({x, 0}); break;
                case 3: p.push_back({x, -x}); break;
                case 4: p.push_back({x < 0 ? L - x : H - x, y < 0 ? L - y : H - y}); break;
                default: p.push_back({x, y});
            }
        }
        certify(p, t < 1600);
    }
    std::vector<ManhattanPoint> p;
    for (int i = 0; i < 200000; ++i) p.push_back({i, -i});
    const auto mst = manhattan_mst(p);
    assert(mst.weight == 399998 && mst.edges.size() == 199999);
}
