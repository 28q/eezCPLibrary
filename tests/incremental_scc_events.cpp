#include "../daily/graph/incremental_scc_events.hpp"
#include <cassert>
#include <numeric>
#include <random>

using eez::daily::incremental_scc_events;
using Edges = std::vector<std::pair<int, int>>;

void check(int n, const Edges& edges) {
    const auto events = incremental_scc_events(n, edges);
    const int m = edges.size();
    std::vector<int> id(n);
    std::iota(id.begin(), id.end(), 0);
    std::vector<std::vector<bool>> graph(n, std::vector<bool>(n));
    for (int i = 0; i < n; ++i) graph[i][i] = true;
    std::size_t j = 0;
    for (int p = 0; p <= m; ++p) {
        if (p) graph[edges[p-1].first][edges[p-1].second] = true;
        while (j < events.size() && events[j].prefix == p) {
            assert(p > 0);
            const auto e = events[j++];
            assert(e.u >= 0 && e.u < n && e.v >= 0 && e.v < n);
            const int u = id[e.u], v = id[e.v];
            assert(u != v);
            for (int& x : id) if (x == v) x = u;
        }
        if (j < events.size()) assert(events[j].prefix > p);
        auto reach = graph;
        for (int k = 0; k < n; ++k) for (int x = 0; x < n; ++x)
            for (int y = 0; y < n; ++y) if (reach[x][k] && reach[k][y]) reach[x][y] = true;
        for (int x = 0; x < n; ++x) for (int y = 0; y < n; ++y)
            assert((id[x] == id[y]) == (reach[x][y] && reach[y][x]));
    }
    assert(j == events.size());
}

int main() {
    check(0, {});
    check(12, {});
    check(4, {{0, 0}, {1, 1}, {2, 2}, {2, 2}});
    check(5, {{0, 1}, {1, 2}, {2, 0}, {3, 0}, {2, 3}, {3, 0}, {2, 0}});
    check(8, {{0, 1}, {1, 0}, {1, 2}, {2, 3}, {3, 2}, {3, 4}, {4, 5}, {5, 4}, {5, 0}});

    std::mt19937 rng(1192);
    for (int t = 0; t < 3300; ++t) {
        const int n = 1 + rng() % 9;
        Edges edges;
        for (int i = rng() % 40; i > 0; --i) edges.emplace_back(rng() % n, rng() % n);
        check(n, edges);
    }
    for (int mask = 0; mask < (1 << 9); ++mask) {
        Edges edges;
        for (int k = 0; k < 9; ++k) if ((mask >> k) & 1) edges.emplace_back(k/3, k%3);
        check(3, edges);
        std::reverse(edges.begin(), edges.end());
        check(3, edges);
    }

    constexpr int n = 120000;
    Edges chain;
    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i);
    assert(incremental_scc_events(n, chain).empty());
    chain.emplace_back(n - 1, 0);
    const auto one = incremental_scc_events(n, chain);
    assert(static_cast<int>(one.size()) == n - 1);
    for (auto e : one) assert(e.prefix == n);

    try { incremental_scc_events(-1, {}); assert(false); }
    catch (const std::invalid_argument&) {}
    try { incremental_scc_events(0, {{0, 0}}); assert(false); }
    catch (const std::out_of_range&) {}
}
