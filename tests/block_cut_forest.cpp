#include "../daily/graph/BlockCutForest.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using eez::daily::BlockCutForest;
using Edge = std::pair<int, int>;

static void check(int n, const std::vector<Edge>& edges) {
    const unsigned all = (1U << n) - 1;
    std::vector<unsigned> adj(n);
    for (auto [u, v] : edges) { adj[u] |= 1U << v; adj[v] |= 1U << u; }
    const auto reach = [&](unsigned mask, int x) {
        unsigned seen = 0, pending = 1U << x;
        while (pending) {
            const auto v = std::countr_zero(pending);
            seen |= 1U << v;
            pending = (pending | (adj[v] & mask)) & ~seen;
        }
        return seen;
    };
    const auto connected = [&](unsigned mask) {
        return !mask || reach(mask, std::countr_zero(mask)) == mask;
    };
    std::vector<unsigned> expected;
    for (unsigned s = all; s; --s) {
        if (!connected(s)) continue;
        bool block = true;
        for (unsigned t = s; t; t &= t - 1)
            if (!connected(s ^ (t & -t))) { block = false; break; }
        if (block && std::none_of(expected.begin(), expected.end(), [&](unsigned t) {
            return (s & t) == s;
        })) expected.push_back(s);
    }
    const BlockCutForest forest(n, edges);
    std::vector<unsigned> actual;
    for (const auto& b : forest.blocks()) {
        unsigned mask = 0;
        for (int v : b) {
            assert(0 <= v && v < n && !(mask & (1U << v)));
            mask |= 1U << v;
        }
        actual.push_back(mask);
    }
    assert(forest.edge_blocks().size() == edges.size());
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto [u, v] = edges[i];
        const auto id = forest.edge_blocks()[i];
        const auto uv = (1U << u) | (1U << v);
        assert(id < actual.size() && (actual[id] & uv) == uv);
        assert(std::count_if(actual.begin(), actual.end(),
                             [&](unsigned b) { return (b & uv) == uv; }) == 1);
    }
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());
    assert(actual == expected);

    const auto parts = [&](unsigned mask) {
        int count = 0;
        for (unsigned missing = mask; missing;) {
            const auto r = reach(mask, std::countr_zero(missing));
            missing &= ~r;
            ++count;
        }
        return count;
    };
    assert(forest.components() == parts(all));
    for (int x = 0; x < n; ++x) {
        const unsigned mask = all ^ (1U << x);
        const int c = parts(mask);
        assert(forest.components_without(x) == c && forest.is_articulation(x) == (c > parts(all)));
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                const bool expected_connected = u != x && v != x && (reach(mask, u) & (1U << v));
                assert(forest.connected_without(u, v, x) == expected_connected);
            }
    }
    const auto incidence = forest.incidence_edges();
    std::vector<std::size_t> parent(n + forest.blocks().size());
    std::iota(parent.begin(), parent.end(), std::size_t(0));
    const auto find = [&](std::size_t x) { while (parent[x] != x) x = parent[x]; return x; };
    for (auto [u, b] : incidence) {
        assert(u < static_cast<unsigned>(n) && b >= static_cast<unsigned>(n) && b < parent.size());
        assert(find(u) != find(b));
        parent[find(u)] = find(b);
    }
    assert(incidence.size() + static_cast<std::size_t>(forest.components()) == parent.size());
}

int main() {
    std::mt19937 rng(498051);
    check(0, {});
    check(1, {});
    check(5, {{0, 1}, {0, 1}, {0, 1}, {1, 2}, {2, 0}, {2, 3}});
    for (int t = 0; t < 4600; ++t) {
        const int n = 1 + rng() % 9;
        const int m = n > 1 ? rng() % 25 : 0;
        std::vector<Edge> e;
        for (int i = 0; i < m; ++i) {
            int v = rng() % n, u = rng() % (n - 1);
            if (u >= v) ++u;
            e.emplace_back(v, u);
        }
        check(n, e);
    }
    constexpr int n = 500000;
    std::vector<Edge> edges;
    for (int i = 1; i < n; ++i) edges.emplace_back(i - 1, i);
    {
        const BlockCutForest path(n, edges);
        assert(path.components() == 1 && path.blocks().size() == n - 1);
        assert(!path.connected_without(0, n - 1, n / 2) && path.connected_without(0, 3, 4));
        assert(path.components_without(n - 1) == 1 && path.components_without(n / 2) == 2);
    }
    for (auto& e : edges) e.first = 0;
    {
        const BlockCutForest star(n, edges);
        assert(star.components_without(0) == n - 1 && star.is_articulation(0));
        assert(!star.connected_without(1, n - 1, 0) && star.connected_without(1, n - 1, 2));
    }
    bool bad = false;
    try { (void)BlockCutForest(1, std::vector<Edge>{{0, 0}}); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)BlockCutForest(1, std::vector<Edge>{{0, 1}}); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
