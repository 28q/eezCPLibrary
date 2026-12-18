#include "../daily/graph/BellmanFord.hpp"
#include "../daily/graph/Lowlink.hpp"
#include "../daily/graph/MaxFlow.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Pair = std::pair<int, int>;

std::vector<int> labels(int n, const std::vector<Pair>& es, int removed,
                        const std::vector<bool>& skip) {
    std::vector<int> p(n, -1);
    for (int r = 0; r < n; ++r) if (r != removed && p[r] == -1) {
        p[r] = r;
        bool changed;
        do {
            changed = false;
            for (std::size_t i = 0; i < es.size(); ++i) if (!skip[i]) {
                auto [u,v] = es[i];
                if (u == removed || v == removed) continue;
                if (p[v] == r) std::swap(u,v);
                if (p[u] == r && p[v] == -1) {
                    p[v] = r; changed = true;
                }
            }
        } while (changed);
    }
    return p;
}

int main() {
    std::mt19937 rng(129087);
    auto sample = [&](int n) { return int(rng() % n); };
    for (int z = 0; z < 2400; ++z) {
        int n = 1 + sample(9), m = sample(25);
        std::vector<Pair> es(m);
        for (auto& [u,v] : es) { u = sample(n); v = sample(n); }
        Lowlink g(n, es);
        std::vector<bool> skip(m);
        const auto count = [&](const auto& p) {
            int c = 0; for (int i = 0; i < n; ++i) c += p[i] == i; return c;
        };
        int c = count(labels(n, es, -1, skip));
        for (int e = 0; e < m; ++e) {
            skip[e] = true;
            assert((count(labels(n, es, -1, skip)) > c) == g.is_bridge[e]);
            skip[e] = false;
        }
        for (int v = 0; v < n; ++v)
            assert((count(labels(n, es, v, skip)) > c) == g.articulation[v]);
        auto p = labels(n, es, -1, g.is_bridge);
        assert(count(p) == static_cast<int>(g.groups.size()));
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
            assert((p[i] == p[j]) == (g.component[i] == g.component[j]));
        assert(g.bridge_forest.size() == static_cast<std::size_t>(count(p) - c));
        for (auto [a,b,e] : g.bridge_forest) {
            assert(g.is_bridge[e]);
            assert(a == g.component[es[e].first] && b == g.component[es[e].second]);
        }
    }
    for (int z = 0; z < 2000; ++z) {
        int n = 2 + sample(7), m = sample(30), s = sample(n), t = sample(n - 1);
        t += t >= s;
        MaxFlow g(n);
        for (int e = 0; e < m; ++e) {
            int u = sample(n), v = sample(n), c = sample(20);
            assert(g.add_edge(u,v,c) == static_cast<std::size_t>(e));
        }
        long long want = 1000000;
        for (int mask = 0; mask < (1<<n); ++mask) {
            if (!(mask>>s&1) || (mask>>t&1)) continue;
            long long c = 0;
            for (int e = 0; e < m; ++e) {
                auto [u,v,cap,f] = g.edge(e);
                assert(f == 0);
                if ((mask>>u&1) && !(mask>>v&1)) c += cap;
            }
            want = std::min(want,c);
        }
        const int limit = sample(30);
        const auto a = g.flow(s,t,limit), b = g.flow(s,t);
        assert(a == std::min<long long>(limit,want) && a+b == want && g.flow(s,t) == 0);
        auto src = g.min_cut(s);
        assert(src[s] && !src[t]);
        long long cut = 0;
        std::vector<long long> net(n);
        for (int e = 0; e < m; ++e) {
            auto [u,v,cap,f] = g.edge(e);
            assert(0 <= f && f <= cap);
            net[u] += f; net[v] -= f;
            if (src[u] && !src[v]) cut += cap;
        }
        assert(cut == want);
        for (int u = 0; u < n; ++u) assert(net[u] == (u == s ? want : u == t ? -want : 0));
    }
    using State = BellmanFordResult::State;
    for (int z = 0; z < 3500; ++z) {
        constexpr int inf = 100000000;
        const int n = 1 + sample(9), m = sample(30), s = sample(n);
        std::vector<BellmanFordEdge> es;
        std::vector d(n, std::vector(n, inf));
        for (int u = 0; u < n; ++u) d[u][u] = 0;
        for (int i = 0; i < m; ++i) {
            int u = sample(n), v = sample(n), w = sample(17)-6;
            es.push_back({u,v,w});
            d[u][v] = std::min(d[u][v],w);
        }
        for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)
            if (d[u][k] != inf && d[k][v] != inf) d[u][v] = std::min(d[u][v], d[u][k]+d[k][v]);
        auto r = bellman_ford(n, es, s);
        for (int t = 0; t < n; ++t) {
            bool affected = false;
            for (int k = 0; k < n; ++k) affected |= d[s][k] != inf && d[k][k] < 0 && d[k][t] != inf;
            if (affected) assert(r.state[t] == State::negative_infinity);
            else if (d[s][t] == inf) assert(r.state[t] == State::unreachable);
            else {
                assert(r.state[t] == State::finite && r.distance[t] == d[s][t]);
                long long cost = 0;
                int u = s;
                auto p = r.edge_path(t);
                assert(p.size() < static_cast<std::size_t>(n));
                for (auto i : p) {
                    auto [a,b,w] = es[i];
                    assert(a == u); u = b; cost += w;
                }
                assert(u == t && cost == d[s][t]);
            }
        }
    }
    {
        // During the final relaxation scan, every descending-cost parallel
        // edge qualifies before vertex 1 propagates its negative infinity.
        // Its large outgoing list must be visited only once.
        constexpr int m = 100000;
        std::vector<BellmanFordEdge> parallel;
        for (int i = 0; i < m; ++i) parallel.push_back({0,1,-i});
        for (int i = 0; i < m; ++i) parallel.push_back({1,1,0});
        parallel.push_back({0,0,-2LL*m});
        auto r = bellman_ford(2, parallel, 0);
        assert(r.state[0] == State::negative_infinity && r.state[1] == State::negative_infinity);
    }
    constexpr int n = 200000;
    std::vector<Pair> chain;
    MaxFlow flow(n);
    for (int u = 1; u < n; ++u) { chain.emplace_back(u-1,u); flow.add_edge(u-1,u,3); }
    Lowlink g(n, chain);
    assert(g.groups.size() == n && g.bridge_forest.size() == n-1 && flow.flow(0,n-1) == 3);
    assert(Lowlink(0, {}).groups.empty());
    MaxFlow huge(2);
    auto loop = huge.add_edge(0,0,7), edge = huge.add_edge(0,1,std::numeric_limits<long long>::max());
    assert(huge.flow(0,1) == std::numeric_limits<long long>::max());
    assert(huge.edge(loop).flow == 0 && huge.edge(edge).flow == huge.edge(edge).capacity);
    constexpr auto lo = std::numeric_limits<long long>::min();
    constexpr auto hi = std::numeric_limits<long long>::max();
    std::vector<BellmanFordEdge> exact{{0,1,lo},{0,2,hi}};
    auto r = bellman_ford(3, exact, 0);
    assert(r.distance[1] == lo && r.distance[2] == hi);
    exact.emplace_back(1,2,-1);
    try { bellman_ford(3, exact, 0); assert(false); } catch (const std::overflow_error&) {}
}
