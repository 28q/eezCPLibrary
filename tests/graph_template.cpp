#include "../daily/graph/GraphAlgorithms.hpp"
#include "../daily/graph/GraphAdapters.hpp"
#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <sstream>
#include <string>

using namespace eez::daily;
using ll = long long;
std::mt19937 rng(981723);
int pick(int n) { return static_cast<int>(rng() % n); }

template<class Exception, class F> void throws(F f) {
    bool caught = false;
    try { f(); } catch (const Exception&) { caught = true; }
    assert(caught);
}

template<class C, bool D> void check_storage(const Graph<C,D>& g) {
    const auto csr = g.csr();
    auto adj = g.adjacency(); auto weighted = g.weighted_adjacency();
    auto indeg = g.in_degrees(), outdeg = g.out_degrees();
    std::vector<int> count(g.edge_count()), in(g.size());
    assert(csr.size() == g.size() && g.endpoints().size() == g.edges().size());
    for (int v = 0; v < g.size(); ++v) {
        assert(csr[v].size() == g[v].size() && outdeg[v] == g[v].size());
        for (std::size_t i = 0; i < g[v].size(); ++i) {
            auto a = g[v][i]; const auto& e = g.edge(a.id);
            assert(e.id == a.id);
            assert((e.from == v && e.to == a.to) || (!D && e.to == v && e.from == a.to));
            assert(csr[v][i].to == a.to && csr[v][i].id == a.id);
            assert(adj[v][i] == a.to && weighted[v][i].first == a.to);
            assert(weighted[v][i].second == e.cost);
            ++count[a.id]; ++in[a.to];
        }
    }
    for (int c : count) assert(c == (D ? 1 : 2));
    for (int v = 0; v < g.size(); ++v) assert(indeg[v] == static_cast<std::size_t>(in[v]));
}

template<class C, bool D, class T>
void check_path(const Graph<C,D>& g, const GraphPaths<T>& r, int v, bool hops = false) {
    auto vs = r.path(v), es = r.edge_path(v);
    if (!r.dist[v]) { assert(vs.empty() && es.empty() && r.root[v] == -1); return; }
    assert(vs.size() == es.size() + 1 && vs.back() == v && vs.front() == r.root[v]);
    assert(es.size() < static_cast<std::size_t>(g.size()));
    T distance = 0;
    for (std::size_t i = 0; i < es.size(); ++i) {
        const auto& e = g.edge(es[i]);
        assert((e.from == vs[i] && e.to == vs[i+1]) ||
               (!D && e.to == vs[i] && e.from == vs[i+1]));
        distance += hops ? T{1} : static_cast<T>(e.cost);
    }
    assert(distance == *r.dist[v]);
}

void boundaries() {
    UndirectedGraph<> g(3);
    assert(g.add_edge(0, 1, 7) == 0 && g.add_edge(0, 1, 2) == 1);
    assert(g.add_edge(1, 1, 0) == 2);
    g.set_cost(0, 9); check_storage(g);
    assert(g.cost(g[1][0]) == 9);
    assert(g.add_vertex() == 3 && g.size() == 4);
    auto snapshot = g.csr();
    g.add_edge(2, 3); assert(snapshot[2].empty());
    throws<std::invalid_argument>([]{ Graph<> bad(-1); });
    throws<std::invalid_argument>([&]{ g.reserve_edges(-1); });
    throws<std::out_of_range>([&]{ g.add_edge(4, 0); });
    assert(g.edge_count() == 4);
    throws<std::out_of_range>([&]{ (void)g[-1]; });
    throws<std::out_of_range>([&]{ (void)g.edge(-1); });
    throws<std::out_of_range>([&]{ (void)snapshot[-1]; });
    throws<std::out_of_range>([&]{ (void)bfs(g, -1); });
    throws<std::out_of_range>([&]{ (void)dfs_forest(g, {4}); });
    std::vector<int> ids{77}, vertices{1, 0};
    auto sub = g.induced(vertices, ids);
    assert((ids == std::vector<int>{0, 1, 2}) && sub.edge(0).from == 1);
    check_storage(sub);
    vertices = {1, 1};
    throws<std::invalid_argument>([&]{ (void)g.induced(vertices, ids); });
    assert((ids == std::vector<int>{0, 1, 2}));
    vertices = {};
    assert(g.induced(vertices, ids).size() == 0 && ids.empty());
    assert(bfs(g, std::vector<int>{}).path(0).empty());
    assert(bfs(g, std::vector<int>{0, 0}).dist[1] == 1);
    assert(zero_one_bfs(DirectedGraph<>(1), 0).edge_path(0).empty());
    Graph<> empty;
    check_storage(empty);
    assert(dfs_forest(empty).preorder.empty() && connected_components(empty).empty());
    assert(scc_ids(empty).count == 0 && lowlink(empty).groups.empty());
    assert(kruskal_forest(empty).components == 0 && bipartite_coloring(empty).bipartite());
    assert(minimum_euler_trail_cover(empty).empty());
    assert(topological_sort(DirectedGraph<>(0)).acyclic());

    std::istringstream input("1 2 8 2 2 -3");
    auto read = DirectedGraph<>::read(input, 2, 2, true);
    assert(read.edge(0).cost == 8 && read.edge(1).cost == -3); check_storage(read);
    std::istringstream unweighted("0 1 1 1");
    assert(Graph<int>::read(unweighted, 2, 2, false, 0).edge(1).cost == 1);
    for (const std::string text : {"1", "1 2 x", "-9223372036854775808 1 0", "3 1 0"}) {
        std::istringstream bad(text);
        throws<std::exception>([&]{ (void)Graph<>::read(bad, 2, 1, true); });
    }
    throws<std::invalid_argument>([&]{ (void)Graph<>::read(input, 2, -1); });
    throws<std::invalid_argument>([&]{ (void)Graph<>::read(input, 2, 0, false, 2); });

    DirectedGraph<> large(4);
    large.add_edge(0, 1, LLONG_MAX); large.add_edge(1, 2, 1); large.add_edge(1, 3, 0);
    auto r = dijkstra(large, 0);
    assert(r.dist[1] == LLONG_MAX && !r.dist[2] && r.dist[3] == LLONG_MAX);
    check_path(large, r, 3);
    large.add_edge(2, 2, -1);
    throws<std::invalid_argument>([&]{ (void)dijkstra(large, 0); }); // Unreachable negative edge.
    throws<std::invalid_argument>([&]{ (void)zero_one_bfs(g, 0); });
    DirectedGraph<unsigned long long> wide(2); wide.add_edge(0, 1, ULLONG_MAX);
    assert(dijkstra(wide, 0).dist[1] == ULLONG_MAX);
    throws<std::overflow_error>([&]{ (void)weighted_digraph(wide); });
    DirectedGraph<double> real(3);
    real.add_edge(0, 1, 0.5); real.add_edge(1, 2, 0.25);
    assert(dijkstra(real, 0).dist[2] == 0.75);
    real.set_cost(0, std::numeric_limits<double>::quiet_NaN());
    throws<std::invalid_argument>([&]{ (void)dijkstra(real, 0); });
    Graph<double> nan(2); nan.add_edge(0, 1, std::numeric_limits<double>::infinity());
    throws<std::invalid_argument>([&]{ (void)kruskal_forest(nan); });
}

template<bool D> void random_graphs() {
    for (int z = 0; z < 700; ++z) {
        int n = 1 + pick(8), m = pick(23);
        Graph<ll,D> g(n);
        for (int i = 0; i < m; ++i) g.add_edge(pick(n), pick(n), pick(2));
        check_storage(g); check_storage(g.reversed()); check_storage(g.as_undirected());
        for (int i = 0; i < m; ++i) {
            const auto& e = g.edge(i); auto rev = g.reversed().edge(i);
            assert(rev.from == (D ? e.to : e.from) && rev.to == (D ? e.from : e.to));
            assert(rev.cost == e.cost && rev.id == e.id);
        }
        constexpr int inf = 10000;
        std::vector<std::vector<int>> d(n, std::vector<int>(n, inf)), hop = d;
        for (int v = 0; v < n; ++v) d[v][v] = hop[v][v] = 0;
        for (int v = 0; v < n; ++v) for (auto a : g[v]) {
            d[v][a.to] = std::min(d[v][a.to], static_cast<int>(g.cost(a)));
            hop[v][a.to] = std::min(hop[v][a.to], 1);
        }
        for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) {
            d[u][v] = std::min(d[u][v], d[u][k] + d[k][v]);
            hop[u][v] = std::min(hop[u][v], hop[u][k] + hop[k][v]);
        }
        std::vector<int> sources;
        for (int i = pick(n + 2); i > 0; --i) sources.push_back(pick(n));
        auto a = bfs(g, sources); auto b = dijkstra(g, sources); auto c = zero_one_bfs(g, sources);
        for (int v = 0; v < n; ++v) {
            int best = inf, steps = inf;
            for (int s : sources) { best = std::min(best, d[s][v]); steps = std::min(steps, hop[s][v]); }
            assert(b.dist[v] == c.dist[v]);
            assert((best == inf) == !b.dist[v]);
            if (b.dist[v]) assert(*b.dist[v] == best);
            assert((steps == inf) == !a.dist[v]);
            if (a.dist[v]) assert(*a.dist[v] == steps);
            check_path(g, a, v, true); check_path(g, b, v); check_path(g, c, v);
        }
        auto dfs = dfs_forest(g, {n-1, n-1});
        assert(static_cast<int>(dfs.preorder.size()) == n && static_cast<int>(dfs.postorder.size()) == n);
        std::vector<int> pos(n);
        for (int i = 0; i < n; ++i) pos[dfs.postorder[i]] = i;
        for (int v = 0; v < n; ++v) {
            assert(dfs.preorder[dfs.tin[v]] == v && dfs.tout[v] > dfs.tin[v]);
            if (int p = dfs.parent[v]; p != -1) {
                assert(dfs.tin[p] < dfs.tin[v] && dfs.tout[v] <= dfs.tout[p]);
                assert(pos[v] < pos[p] && dfs.depth[v] == dfs.depth[p] + 1);
                const auto& e = g.edge(dfs.parent_edge[v]);
                assert((e.from == p && e.to == v) || (!D && e.from == v && e.to == p));
            }
        }
        auto scc = strongly_connected_components(g);
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)
            assert((scc.id[u] == scc.id[v]) == (d[u][v] != inf && d[v][u] != inf));
        auto groups = connected_components(g);
        auto weak = g.as_undirected();
        std::vector<int> component(n);
        for (std::size_t i = 0; i < groups.size(); ++i) for (int v : groups[i]) component[v] = static_cast<int>(i);
        for (int s = 0; s < n; ++s) {
            auto reachable = bfs(weak, s);
            for (int v = 0; v < n; ++v) assert((component[s] == component[v]) == reachable.dist[v].has_value());
        }
        auto trails = minimum_euler_trail_cover(g);
        std::vector<int> used(m);
        for (const auto& trail : trails) {
            assert(trail.vertices.size() == trail.edges.size() + 1);
            for (std::size_t i = 0; i < trail.edges.size(); ++i) {
                int id = static_cast<int>(trail.edges[i]); ++used.at(id);
                const auto& e = g.edge(id); int u = trail.vertices[i], v = trail.vertices[i+1];
                assert((e.from == u && e.to == v) || (!D && e.from == v && e.to == u));
            }
        }
        for (int use : used) assert(use == 1);
        auto coloring = bipartite_coloring(g);
        bool possible = false;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool valid = true;
            for (const auto& e : g.edges()) valid &= ((mask >> e.from) & 1) != ((mask >> e.to) & 1);
            possible |= valid;
        }
        assert(coloring.bipartite() == possible);
        if constexpr (D) {
            auto topo = topological_sort(g, true);
            bool cyclic = false;
            for (const auto& e : g.edges()) cyclic |= d[e.to][e.from] != inf;
            assert(topo.acyclic() == !cyclic);
            if (!cyclic) {
                for (int i = 0; i < n; ++i) pos[topo.order[i]] = i;
                for (const auto& e : g.edges()) assert(pos[e.from] < pos[e.to]);
            }
        } else {
            auto low = lowlink(g);
            for (int removed = 0; removed < m; ++removed) {
                Graph<> h(n);
                for (const auto& e : g.edges()) if (e.id != removed) h.add_edge(e.from, e.to);
                assert(low.is_bridge[removed] == (connected_components(h).size() > groups.size()));
            }
        }
    }
}

void spanning_forests() {
    for (int z = 0; z < 400; ++z) {
        int n = 1 + pick(6), m = pick(11);
        Graph<int> g(n);
        for (int i = 0; i < m; ++i) g.add_edge(pick(n), pick(n), pick(15) - 7);
        auto verify = [&](auto comparator, bool maximum) {
            auto r = kruskal_forest(g, comparator);
            int components = static_cast<int>(connected_components(g).size());
            assert(r.components == components && static_cast<int>(r.edge_ids.size()) == n - components);
            int cost = 0; for (int id : r.edge_ids) cost += g.edge(id).cost;
            int best = maximum ? INT_MIN : INT_MAX;
            for (int mask = 0; mask < (1 << m); ++mask) {
                UnionFind uf(n); int sum = 0; bool forest = true;
                for (int i = 0; i < m; ++i) if ((mask >> i) & 1) {
                    const auto& e = g.edge(i); forest &= uf.merge(e.from, e.to); sum += e.cost;
                }
                if (forest && static_cast<int>(uf.component_count()) == components)
                    best = maximum ? std::max(best, sum) : std::min(best, sum);
            }
            assert(cost == best);
        };
        verify(std::less<>{}, false); verify(std::greater<>{}, true);
    }
    Graph<> ties(3); ties.add_edge(0, 1); ties.add_edge(1, 2); ties.add_edge(0, 2);
    assert((kruskal_forest(ties).edge_ids == std::vector<int>{0, 1}));
}

void adapters() {
    for (int z = 0; z < 300; ++z) {
        int n = 1 + pick(8);
        DirectedGraph<> g(n);
        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v)
            if (pick(3) == 0) g.add_edge(u, v, pick(19) - 9); // A DAG with negative edges.
        auto all = floyd_warshall(g);
        for (int s = 0; s < n; ++s) {
            std::vector<std::optional<ll>> want(n); want[s] = 0;
            for (int u = 0; u < n; ++u) if (want[u]) for (auto a : g[u]) {
                ll next = *want[u] + g.cost(a);
                if (!want[a.to] || next < *want[a.to]) want[a.to] = next;
            }
            auto one = bellman_ford(g, s);
            for (int v = 0; v < n; ++v) {
                assert(all.distance(s, v) == want[v]);
                assert((one.state[v] == BellmanFordResult::State::finite) == want[v].has_value());
                if (want[v]) {
                    assert(one.distance[v] == *want[v]); ll total = 0; int u = s;
                    for (auto id : one.edge_path(v)) { const auto& e = g.edge(static_cast<int>(id)); assert(e.from == u); u = e.to; total += e.cost; }
                    assert(u == v && total == *want[v]);
                }
            }
        }
    }
    Graph<> undirected(3); undirected.add_edge(1, 0, 2); undirected.add_edge(2, 1, 3);
    assert((bellman_ford(undirected, 0).edge_path(2) == std::vector<std::size_t>{0, 1}));
    assert(floyd_warshall(undirected).distance(0, 2) == 5);
    auto wg = weighted_digraph(undirected);
    assert(eez::daily::dijkstra(wg, 0).dist[2] == 5);
    DirectedGraph<> negative(4); negative.add_edge(0, 1, 1); negative.add_edge(1, 2, -2);
    negative.add_edge(2, 1, 1); negative.add_edge(2, 3, 0);
    assert(bellman_ford(negative, 0).state[3] == BellmanFordResult::State::negative_infinity);
    assert(floyd_warshall(negative).state(0, 3) == FloydWarshall::State::negative_infinity);
    DirectedGraph<> capacities(4);
    capacities.add_edge(0, 1, 3); capacities.add_edge(0, 2, 2); capacities.add_edge(1, 3, 2);
    capacities.add_edge(2, 3, 4); capacities.add_edge(1, 2, 1);
    auto network = max_flow_network(capacities);
    assert(network.flow(0, 3) == 5 && network.edge(4).from == 1);
    DirectedGraph<> costs(3); costs.add_edge(0, 1, 2); costs.add_edge(1, 2, -1); costs.add_edge(0, 2, 5);
    std::vector<int> cap{2, 2, 1};
    auto mincost = min_cost_flow_network(costs, [&](int id){ return cap[id]; });
    auto result = mincost.flow(0, 2, 3);
    assert(result.flow == 3 && result.cost == 7);
}

void deep_graph() {
    constexpr int n = 200000;
    DirectedGraph<int> g(n); g.reserve_edges(n - 1);
    for (int i = 1; i < n; ++i) g.add_edge(i-1, i);
    auto r = dfs_forest(g);
    assert(r.depth.back() == n-1 && r.tout[0] == n);
    assert(dijkstra(g, 0).dist.back() == n-1 && scc_ids(g).count == n);
}

int main() {
    boundaries(); random_graphs<false>(); random_graphs<true>();
    spanning_forests(); adapters(); deep_graph();
}
