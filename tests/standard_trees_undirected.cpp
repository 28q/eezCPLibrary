#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include "../daily/tree/TreeDiameter.hpp"
#include "../daily/tree/CentroidDecomposition.hpp"
#include "../daily/graph/BipartiteColoring.hpp"
#include "../daily/graph/KruskalForest.hpp"
using namespace eez::daily;
using Pair = std::pair<int,int>;
using Edges = std::vector<Pair>;
using i64 = std::int64_t;
std::mt19937 g(20261218);
int pick(int n) { return int(g() % unsigned(n)); }
template<class E, class F> void throws(F f) {
    bool caught = false; try { f(); } catch (const E&) { caught = true; } assert(caught);
}

// All pairs, independent of sweeps and of the centroid tree.
std::vector<std::vector<i64>> distances(int n, const std::vector<TreeLengthEdge>& e) {
    std::vector d(n, std::vector<i64>(n, 1LL << 40));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    for (auto [u,v,w] : e) d[u][v] = d[v][u] = w;
    for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
        d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
    return d;
}
void test_diameter(int n, const std::vector<TreeLengthEdge>& e) {
    auto r = tree_diameter(n, e);
    if (n == 0) { assert(r.path.empty() && r.centers.empty() && r.length == 0 && r.radius == 0); return; }
    auto d = distances(n, e);
    std::vector<i64> ecc(n);
    for (int i = 0; i < n; ++i) ecc[i] = *std::max_element(d[i].begin(), d[i].end());
    assert(ecc == r.eccentricity && *std::min_element(ecc.begin(), ecc.end()) == r.radius);
    assert(*std::max_element(ecc.begin(), ecc.end()) == r.length);
    std::vector<int> centers;
    for (int i = 0; i < n; ++i) if (ecc[i] == r.radius) centers.push_back(i);
    assert(centers == r.centers && !r.path.empty());
    assert(d[r.path.front()][r.path.back()] == r.length);
    std::vector<bool> seen(n);
    for (std::size_t i = 0; i < r.path.size(); ++i) {
        int u = r.path[i]; assert(!seen[u]); seen[u] = true;
        if (i) {
            int v = r.path[i-1];
            assert(std::any_of(e.begin(), e.end(), [&](auto a) {
                return (a.u == u && a.v == v) || (a.v == u && a.u == v);
            }));
        }
    }
}
void test_centroids(int n, const Edges& e) {
    CentroidDecomposition c(n,e,true), lean(n,e);
    assert(lean.dist.empty() && lean.parent == c.parent && lean.level == c.level);
    std::vector<TreeLengthEdge> w; for (auto [u,v]:e) w.push_back({u,v});
    auto d = distances(n,w);
    for (int v = 0; v < n; ++v) {
        int u = v;
        assert(int(c.dist[v].size()) == c.level[v] + 1);
        for (int l = c.level[v]; l >= 0; --l) {
            assert(u >= 0 && c.level[u] == l && d[u][v] == c.dist[v][l]); u = c.parent[u];
        }
        assert(u == -1);
    }
    // Delete earlier centroids in an independently built adjacency matrix:
    // the surviving component must split into pieces of at most half its size.
    for (int s = 0; s < n; ++s) {
        std::vector<bool> active(n);
        for (int i = 0; i < n; ++i) active[i] = c.level[i] >= c.level[s];
        auto flood = [&](int x) {
            std::vector<int> q{x}; active[x] = false;
            for (std::size_t k = 0; k < q.size(); ++k)
                for (int j = 0; j < n; ++j) if (active[j] && d[q[k]][j] == 1) {
                    q.push_back(j); active[j] = false;
                }
            return int(q.size());
        };
        auto backup = active; int count = flood(s); active = backup; active[s] = false;
        for (int j = 0; j < n; ++j) if (active[j] && d[s][j] == 1) assert(2*flood(j) <= count);
        // The same component contains exactly the centroid descendants of s.
        for (int v = 0; v < n; ++v) {
            int a = v; while (a != -1 && c.level[a] > c.level[s]) a = c.parent[a];
            assert((a == s) == (backup[v] && !active[v]));
        }
    }
}
void test_bipartite(int n, const Edges& e) {
    bool possible = false;
    for (int b = 0; b < 1 << n; ++b) {
        bool good = true;
        for (auto [u,v] : e) if (((b >> u) & 1) == ((b >> v) & 1)) { good = false; break; }
        if (good) { possible = true; break; }
    }
    auto r = bipartite_coloring(n, e); assert(r.bipartite() == possible);
    if (possible) {
        assert(int(r.color.size()) == n && r.odd_vertices.empty());
        for (int c : r.color) assert(c == 0 || c == 1);
        for (auto [u,v] : e) assert(r.color[u] != r.color[v]);
    } else {
        int k = int(r.odd_vertices.size()); assert((k & 1) && int(r.odd_edges.size()) == k && r.color.empty());
        std::vector<bool> used(n), used_edge(e.size());
        for (int i = 0; i < k; ++i) {
            int v = r.odd_vertices[i], w = r.odd_vertices[(i+1)%k], id = r.odd_edges[i];
            assert(!used.at(v) && !used_edge.at(id)); used[v] = used_edge[id] = true;
            assert(e[id] == Pair(v,w) || e[id] == Pair(w,v));
        }
    }
}
void test_mst(int n, const std::vector<KruskalEdge>& e) {
    int comps = n + 1; i64 lo = 0, hi = 0;
    auto eval = [&](int mask) {
        std::vector<int> labels(n); std::iota(labels.begin(), labels.end(), 0);
        i64 weight = 0; int ct = n;
        for (int i = 0; i < int(e.size()); ++i) if ((mask >> i) & 1) {
            auto [u,v,w] = e[i]; int a = labels[u], b = labels[v];
            if (a == b) return std::pair{-1, i64(0)};
            for (int& l : labels) if (l == a) l = b;
            --ct; weight += w;
        }
        return std::pair{ct,weight};
    };
    for (int mask = 0; mask < (1 << e.size()); ++mask) {
        auto [ct,w] = eval(mask); if (ct < 0) continue;
        if (ct < comps) { comps = ct; lo = hi = w; }
        if (ct == comps) { lo = std::min(lo,w); hi = std::max(hi,w); }
    }
    auto check = [&](KruskalForest r, i64 target) {
        assert(r.components == comps);
        int mask = 0; for (int i : r.edge_ids) { assert(!(mask & (1 << i))); mask |= 1 << i; }
        assert((eval(mask) == std::pair{comps,target}));
    };
    check(kruskal_forest(n,e),lo); check(kruskal_forest(n,e,std::greater<>{}),hi);
}
int main() {
    test_diameter(0, {});
    for (int t = 0; t < 2500; ++t) {
        int n = 1 + pick(17); std::vector<TreeLengthEdge> w; Edges e;
        for (int v = 1; v < n; ++v) {
            int u = pick(v); w.push_back({u,v,pick(8)});
            if (pick(5) != 0) e.emplace_back(u,v);
        }
        std::shuffle(e.begin(),e.end(),g); test_diameter(n,w); test_centroids(n,e);
    }
    for (int t = 0; t < 2400; ++t) {
        int n = 1+pick(8), m = pick(11); Edges e; std::vector<KruskalEdge> w;
        for (int i = 0; i < m; ++i) {
            int u = pick(n), v = pick(n); e.emplace_back(u,v); w.push_back({u,v,pick(9)-4});
        }
        test_bipartite(n,e); test_mst(n,w);
    }
    test_centroids(0,{}); test_mst(0,{}); test_bipartite(0,{});
    // Long odd circuit away from vertex 0; duplicate edges alone are not an odd cycle.
    test_bipartite(8,{{0,1},{0,1},{2,3},{3,4},{4,5},{5,6},{6,2}});
    assert(kruskal_forest(3,std::vector<KruskalEdge>{{1,1,0},{1,2,3},{0,1,3},{0,2,3}}).edge_ids
           == (std::vector<int>{1,2}));
    auto big = std::numeric_limits<i64>::max();
    assert(tree_diameter(2, std::vector<TreeLengthEdge>{{0,1,big}}).radius == big);
    throws<std::overflow_error>([&]{tree_diameter(3,std::vector<TreeLengthEdge>{{0,1,big},{1,2,1}});});
    throws<std::invalid_argument>([]{tree_diameter(2,std::vector<TreeLengthEdge>{{0,1,-1}});});
    throws<std::invalid_argument>([]{tree_diameter(3,std::vector<TreeLengthEdge>{{0,1,1},{0,1,1}});});
    throws<std::invalid_argument>([]{CentroidDecomposition(4,Edges{{0,1},{1,2},{2,0}});});
    throws<std::invalid_argument>([]{CentroidDecomposition(3,Edges{{1,2},{1,2}});});
    throws<std::invalid_argument>([]{CentroidDecomposition(2,Edges{{0,0}});});
    throws<std::out_of_range>([]{kruskal_forest(1,std::vector<KruskalEdge>{{1,1,0}});});
    throws<std::out_of_range>([]{bipartite_coloring(2,Edges{{0,2}});});
    constexpr int n = 100000;
    Edges line; for (int i=1;i<n;++i) line.emplace_back(i-1,i);
    auto cf = CentroidDecomposition(n,line);
    assert(*std::max_element(cf.level.begin(),cf.level.end()) <= 17);
    assert(bipartite_coloring(n,line).bipartite());
    std::cout << "2500 tree/forest pairs; 2400 multigraphs; 100k-chain and boundaries OK\n";
}
