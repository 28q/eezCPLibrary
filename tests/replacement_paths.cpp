#include "../daily/graph/ReplacementPaths.hpp"

#include <cassert>
#include <climits>
#include <random>

using eez::daily::ReplacementPaths;
using Edge = ReplacementPaths::Edge;
static long long oracle(int n, const std::vector<Edge>& e, int s, int t,
                        int id = -1, long long replacement = -1) {
    constexpr long long inf = 1000000;
    std::vector<std::vector<long long>> d(n, std::vector<long long>(n, inf));
    for (int v = 0; v < n; ++v) d[v][v] = 0;
    for (int i = 0; i < int(e.size()); ++i) {
        auto [u,v,w] = e[i];
        if (i == id) {
            if (replacement == -1) continue;
            w = replacement;
        }
        d[u][v] = d[v][u] = std::min(d[u][v], w);
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
    return d[s][t] == inf ? -1 : d[s][t];
}
int main() {
    std::mt19937 rng(998731);
    for (int test = 0; test < 3000; ++test) {
        int n = 1 + rng() % 10, m = rng() % 26;
        int s = rng() % n, t = rng() % n;
        std::vector<Edge> edges;
        for (int j = 0; j < m; ++j)
            edges.push_back({int(rng()%n), int(rng()%n), 1 + static_cast<long long>(rng()%9)});
        ReplacementPaths d(n, edges, s, t);
        assert(d.distance() == oracle(n, edges, s, t));
        for (int j = 0; j < m; ++j) {
            assert(d.without(j) == oracle(n, edges, s, t, j));
            for (long long w : {0LL, 1LL, edges[j].weight, 17LL})
                assert(d.reweighted(j, w) == oracle(n, edges, s, t, j, w));
        }
    }
    ReplacementPaths huge(3, {{0,1,LLONG_MAX-1},{1,2,1}}, 0, 2);
    assert(huge.distance() == LLONG_MAX && huge.without(0) == -1);
    assert(huge.reweighted(0, 0) == 1);
    bool overflow = false;
    try { huge.reweighted(0, LLONG_MAX); }
    catch (const std::overflow_error&) { overflow = true; }
    assert(overflow);
    ReplacementPaths tie(4, {{0,1,1},{0,2,1},{1,3,1},{2,3,1},{0,1,1}}, 0, 3);
    for (int i = 0; i < 5; ++i) assert(tie.without(i) == 2);
    std::vector<Edge> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v-1,v,1});
    path.push_back({0,99999,100000});
    ReplacementPaths deep(100000, std::move(path), 0, 99999);
    assert(deep.distance() == 99999 && deep.without(6391) == 100000);
}
