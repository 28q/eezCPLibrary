#include "../daily/graph/Tournament.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <random>

using eez::daily::Tournament;
using Matrix = std::vector<std::string>;

template<class Error, class F> void rejects(F f) {
    bool caught = false;
    try { f(); } catch (const Error&) { caught = true; }
    assert(caught);
}
Matrix empty_matrix(int n) { return Matrix(n, std::string(n, '0')); }
std::vector<std::vector<bool>> closure(const Matrix& a) {
    const int n = static_cast<int>(a.size());
    std::vector<std::vector<bool>> r(n, std::vector<bool>(n));
    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)
        r[u][v] = u == v || a[u][v] == '1';
    for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v) r[u][v] = r[u][v] || (r[u][k] && r[k][v]);
    return r;
}
void verify_path(const Matrix& a, const std::vector<int>& path, bool cycle, int vertices = -1) {
    const int n = static_cast<int>(a.size());
    if (vertices < 0) vertices = n;
    assert(path.size() == static_cast<std::size_t>(vertices));
    std::vector<bool> seen(n);
    for (int i = 0; i < vertices; ++i) {
        const int v = path[i];
        assert(v >= 0 && v < n && !seen[v]);
        seen[v] = true;
        if (i) assert(a[path[i - 1]][v] == '1');
    }
    if (cycle) assert(vertices >= 3 && a[path.back()][path.front()] == '1');
}
void verify(const Tournament& g, const Matrix& a) {
    const int n = static_cast<int>(a.size());
    assert(g.size() == n);
    const auto reach = closure(a);
    const auto& s = g.scc();
    assert(s.id.size() == a.size());
    const auto ins = g.in_degrees();
    std::vector<bool> seen(n);
    for (int id = 0; id < static_cast<int>(s.groups.size()); ++id) {
        assert(!s.groups[id].empty());
        for (int v : s.groups[id]) {
            assert(v >= 0 && v < n && !seen[v]);
            seen[v] = true;
            assert(s.id[v] == id);
        }
    }
    bool strong = n > 0, transitive = true;
    for (int u = 0; u < n; ++u) {
        assert(seen[u]);
        int degree = 0;
        for (int v = 0; v < n; ++v) {
            assert(g.beats(u, v) == (a[u][v] == '1'));
            degree += a[u][v] == '1';
            assert(g.reachable(u, v) == reach[u][v]);
            assert((s.id[u] == s.id[v]) == (reach[u][v] && reach[v][u]));
            if (s.id[u] < s.id[v]) assert(a[u][v] == '1');
            strong = strong && reach[u][v];
            if (u != v && reach[u][v] && reach[v][u]) transitive = false;
        }
        assert(g.out_degree(u) == degree && g.out_degrees()[u] == degree);
        assert(g.in_degree(u) == n - 1 - degree && ins[u] == n - 1 - degree);
    }
    assert(g.is_strongly_connected() == strong);
    assert(g.is_transitive() == transitive);
    verify_path(a, g.hamiltonian_path(), false);
    const auto cycle = g.hamiltonian_cycle();
    assert(bool(cycle) == (strong && n >= 3));
    if (cycle) verify_path(a, *cycle, true);
    const auto order = g.topological_order();
    assert(bool(order) == transitive);
    if (order) {
        verify_path(a, *order, false);
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j)
            assert(a[(*order)[i]][(*order)[j]] == '1');
    }
}
void flip(Matrix& a, int u, int v) { std::swap(a[u][v], a[v][u]); }

// Independent subset DP: fix the smallest vertex of a cycle as its start.
std::vector<bool> brute_cycle_sizes(const Matrix& a) {
    const int n = static_cast<int>(a.size());
    std::vector<bool> possible(n + 1);
    std::vector<unsigned> endpoints(1u << n);
    for (int v = 0; v < n; ++v) endpoints[1u << v] = 1u << v;
    for (unsigned mask = 1; mask < endpoints.size(); ++mask) {
        const int start = std::countr_zero(mask), count = std::popcount(mask);
        for (unsigned ends = endpoints[mask]; ends; ends &= ends - 1) {
            const int end = std::countr_zero(ends);
            if (count >= 3 && a[end][start] == '1') possible[count] = true;
            for (int v = start + 1; v < n; ++v)
                if (!(mask >> v & 1u) && a[end][v] == '1')
                    endpoints[mask | (1u << v)] |= 1u << v;
        }
    }
    return possible;
}

void verify_convenience(const Tournament& g, const Matrix& a) {
    const int n = g.size();
    for (int k = 0; k <= n + 1; ++k) {
        const auto p = g.path(k);
        assert(bool(p) == (k <= n));
        if (p) verify_path(a, *p, false, k);
        const auto by_edges = g.path_of_length(k);
        assert(bool(by_edges) == (k < n));
        if (by_edges) verify_path(a, *by_edges, false, k + 1);
    }
    std::optional<int> source, sink;
    const auto reverse = g.reversed();
    const auto twice = reverse.reversed();
    for (int v = 0; v < n; ++v) {
        std::vector<int> out, in;
        for (int u = 0; u < n; ++u) {
            if (a[v][u] == '1') out.push_back(u);
            if (a[u][v] == '1') in.push_back(u);
            assert(reverse.beats(v, u) == (a[u][v] == '1'));
            assert(twice.beats(v, u) == (a[v][u] == '1'));
        }
        assert(g.out_neighbors(v) == out && g.in_neighbors(v) == in);
        assert(reverse.out_degree(v) == static_cast<int>(in.size()));
        if (in.empty()) source = v;
        if (out.empty()) sink = v;
    }
    assert(g.source() == source && g.sink() == sink);
    assert(reverse.source() == sink && reverse.sink() == source);
    const int infinity = n + 1;
    std::vector<std::vector<int>> distance(n, std::vector<int>(n, infinity));
    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)
        if (u == v) distance[u][v] = 0;
        else if (a[u][v] == '1') distance[u][v] = 1;
    for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v)
            distance[u][v] = std::min(distance[u][v], distance[u][k] + distance[k][v]);
    std::vector<bool> cycle_sizes;
    if (n <= 6) cycle_sizes = brute_cycle_sizes(a);
    else {
        int largest_scc = 0;
        for (int u = 0; u < n; ++u) {
            int count = 0;
            for (int v = 0; v < n; ++v)
                count += distance[u][v] < infinity && distance[v][u] < infinity;
            largest_scc = std::max(largest_scc, count);
        }
        cycle_sizes.resize(n + 1);
        for (int k = 3; k <= largest_scc; ++k) cycle_sizes[k] = true;
    }
    for (int k = 0; k <= n + 1; ++k) {
        const auto c = g.cycle(k);
        assert(bool(c) == (k <= n && cycle_sizes[k]));
        if (c) verify_path(a, *c, true, k);
    }
    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) {
        if (n > 6 && v != u && v != (u + 7) % n) continue;
        const auto p = g.shortest_path(u, v);
        assert(bool(p) == (distance[u][v] < infinity));
        if (p) {
            assert(p->front() == u && p->back() == v);
            verify_path(a, *p, false, distance[u][v] + 1);
        }
    }
    bool has_triangle = false;
    for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v)
        for (int w = v + 1; w < n; ++w)
            if (a[u][v] == a[v][w] && a[v][w] == a[w][u]) has_triangle = true;
    const auto triangle = g.directed_triangle();
    assert(bool(triangle) == has_triangle);
    if (triangle) verify_path(a, std::vector<int>(triangle->begin(), triangle->end()), true, 3);
}

int main() {
    std::size_t exhaustive = 0;
    // All labelled tournaments, including every orientation on six vertices.
    for (int n = 0; n <= 6; ++n) {
        const int edges = n * (n - 1) / 2;
        for (unsigned mask = 0; mask < (1u << edges); ++mask) {
            auto a = empty_matrix(n);
            int bit = 0;
            for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v, ++bit) {
                const bool uv = (mask >> bit) & 1u;
                a[u][v] = uv ? '1' : '0'; a[v][u] = uv ? '0' : '1';
            }
            Tournament g(a);
            verify(g, a);
            verify_convenience(g, a);
            if (n >= 2) {
                const auto before = g.scc();
                g.flip_edge(0, n - 1); flip(a, 0, n - 1);
                verify(g, a);  // Rebuild after a cached decomposition.
                verify_convenience(g, a);
                g.flip_edge(n - 1, 0); flip(a, 0, n - 1);
                assert(g.scc().id == before.id && g.scc().groups == before.groups);
            }
            ++exhaustive;
        }
    }
    std::mt19937 rng(492314);
    for (int tc = 0; tc < 120; ++tc) {
        const int n = 2 + static_cast<int>(rng() % 45);
        auto a = empty_matrix(n);
        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v) {
            a[u][v] = (rng() & 1u) ? '1' : '0';
            a[v][u] = a[u][v] == '1' ? '0' : '1';
        }
        int calls = 0;
        Tournament g(n, [&](int u, int v) {
            assert(u != v); ++calls; return a[u][v] == '1';
        });
        assert(calls == n * (n - 1));
        for (int j = 0; j < 8; ++j) {
            verify(g, a);
            const int u = static_cast<int>(rng() % n);
            int v = static_cast<int>(rng() % (n - 1));
            if (v >= u) ++v;
            g.flip_edge(u, v); flip(a, u, v);
        }
        verify(g, a);
        verify_convenience(g, a);
        std::vector<int> vertices(n);
        std::iota(vertices.begin(), vertices.end(), 0);
        std::shuffle(vertices.begin(), vertices.end(), rng);
        vertices.resize(n / 2);
        auto sub = empty_matrix(static_cast<int>(vertices.size()));
        for (std::size_t u = 0; u < vertices.size(); ++u)
            for (std::size_t v = 0; v < vertices.size(); ++v) sub[u][v] = a[vertices[u]][vertices[v]];
        verify(g.induced(vertices), sub);
        verify(g.induced({}), {});
        auto copy = g;
        copy.flip_edge(0, 1);
        auto changed = a; flip(changed, 0, 1);
        verify(copy, changed); verify(g, a);
    }
    {
        // Large source-to-sink chain of nontrivial SCCs; all degrees tie in each SCC.
        const int n = 3000;
        Tournament g(n, [](int u, int v) {
            return u / 3 != v / 3 ? u / 3 < v / 3 : (u + 1) % 3 == v % 3;
        });
        const auto& s = g.scc();
        assert(s.groups.size() == static_cast<std::size_t>(n / 3));
        for (int v = 0; v < n; ++v) assert(s.id[v] == v / 3);
        assert(g.reachable(0, n - 1) && !g.reachable(n - 1, 0));
        assert(!g.is_transitive() && !g.hamiltonian_cycle());
        const auto triangle = g.cycle(3);
        assert(triangle && triangle->size() == 3 && !g.cycle(4));
        Tournament ordered(n);
        assert(ordered.is_transitive());
        auto path = ordered.hamiltonian_path();
        for (int v = 0; v < n; ++v) assert(path[v] == v);
    }
    int empty_calls = 0;
    Tournament empty(0, [&](int, int) { ++empty_calls; return false; });
    Tournament singleton(1, [&](int, int) { ++empty_calls; return false; });
    assert(empty_calls == 0 && singleton.is_strongly_connected());
    rejects<std::invalid_argument>([] { Tournament g(-1); });
    rejects<std::invalid_argument>([] { Tournament g(2, [](int, int) { return false; }); });
    rejects<std::invalid_argument>([] { Tournament g(2, [](int, int) { return true; }); });
    for (const Matrix& a : std::vector<Matrix>{{""}, {"1"}, {"00", "0"}, {"00", "00"}, {"01", "10"}, {"0x", "00"}})
        rejects<std::invalid_argument>([&] { Tournament g(a); });
    Tournament g(3);
    rejects<std::out_of_range>([&] { (void)g.beats(-1, 0); });
    rejects<std::out_of_range>([&] { (void)g.beats(0, 3); });
    rejects<std::out_of_range>([&] { (void)g.out_degree(3); });
    rejects<std::out_of_range>([&] { (void)g.in_degree(-1); });
    rejects<std::out_of_range>([&] { (void)g.out_neighbors(3); });
    rejects<std::out_of_range>([&] { (void)g.in_neighbors(-1); });
    rejects<std::out_of_range>([&] { (void)g.reachable(3, 0); });
    rejects<std::out_of_range>([&] { (void)g.reachable(0, -1); });
    rejects<std::out_of_range>([&] { g.flip_edge(0, 3); });
    rejects<std::invalid_argument>([&] { g.flip_edge(1, 1); });
    rejects<std::out_of_range>([&] { (void)g.induced({0, 3}); });
    rejects<std::invalid_argument>([&] { (void)g.induced({1, 1}); });
    rejects<std::invalid_argument>([&] { (void)g.path(-1); });
    rejects<std::invalid_argument>([&] { (void)g.path_of_length(-1); });
    rejects<std::invalid_argument>([&] { (void)g.cycle(-1); });
    assert(!g.path(std::numeric_limits<int>::max()));
    assert(!g.path_of_length(std::numeric_limits<int>::max()));
    assert(!g.cycle(std::numeric_limits<int>::max()));
    rejects<std::out_of_range>([&] { (void)g.shortest_path(-1, 0); });
    rejects<std::out_of_range>([&] { (void)g.shortest_path(0, 3); });
    std::cout << "OK: " << exhaustive << " exhaustive tournaments, all cycle lengths vs subset DP, exact-size paths, shortest paths, triangles, random updates, induced subgraphs, large SCCs, invalid inputs\n";
}
