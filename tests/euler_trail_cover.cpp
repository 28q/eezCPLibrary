#include "../daily/graph/EulerTrailCover.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::daily;
using Edge = std::pair<int, int>;

static int brute(int n, const std::vector<Edge>& edges, bool directed) {
    const int states = 1 << edges.size();
    std::vector<unsigned> endpoint(states);
    endpoint[0] = (1U << n) - 1;
    for (int mask = 0; mask < states; ++mask)
        for (unsigned i = 0; i < edges.size(); ++i) {
            if (mask & (1 << i)) continue;
            const auto [a, b] = edges[i];
            if (endpoint[mask] & (1U << a)) endpoint[mask | (1 << i)] |= 1U << b;
            if (!directed && (endpoint[mask] & (1U << b))) endpoint[mask | (1 << i)] |= 1U << a;
        }
    std::vector<int> dp(states, 100);
    dp[0] = 0;
    for (int s = 1; s < states; ++s)
        for (int t = s; t; t = (t - 1) & s)
            if (endpoint[t]) dp[s] = std::min(dp[s], 1 + dp[s ^ t]);
    return dp.back();
}

static std::size_t certify(int n, const std::vector<Edge>& edges, bool directed) {
    const auto graph = directed ? EulerGraph::directed : EulerGraph::undirected;
    const auto cover = minimum_euler_trail_cover(n, edges, graph);
    std::vector<bool> seen(edges.size());
    for (const auto& t : cover) {
        assert(!t.edges.empty() && t.vertices.size() == 1 + t.edges.size());
        for (std::size_t j = 0; j < t.edges.size(); ++j) {
            const auto id = t.edges[j];
            assert(id < edges.size() && !seen[id]);
            seen[id] = true;
            const Edge e{t.vertices[j], t.vertices[j + 1]};
            assert(e == edges[id] || (!directed && e == Edge(edges[id].second, edges[id].first)));
        }
    }
    assert(std::all_of(seen.begin(), seen.end(), [](bool b) { return b; }));
    return cover.size();
}

int main() {
    std::mt19937 rng(118127);
    for (bool directed : {true, false}) {
        assert(certify(0, {}, directed) == 0);
        assert(certify(5, {}, directed) == 0);
        assert(certify(4, {{0, 0}, {1, 2}, {1, 2}, {2, 1}}, directed) == 2);
        for (int i = 0; i < 5500; ++i) {
            const int n = 1 + rng() % 6;
            const unsigned m = rng() % 10;
            std::vector<Edge> e;
            for (unsigned j = 0; j < m; ++j) {
                const auto a = rng() % n, b = rng() % n;
                e.emplace_back(a, b);
            }
            assert(certify(n, e, directed) == static_cast<std::size_t>(brute(n, e, directed)));
        }
        constexpr int n = 200001;
        std::vector<Edge> e;
        for (int v = 1; v < n; ++v) e.emplace_back(v - 1, v);
        assert(certify(n, e, directed) == 1);
        for (auto& edge : e) edge.first = 0;
        assert(certify(n, e, directed) == (directed ? n - 1U : (n - 1U) / 2));
    }
    bool bad = false;
    try { (void)minimum_euler_trail_cover(-1, {}, EulerGraph::directed); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)minimum_euler_trail_cover(1, std::vector<Edge>{{0, 1}}, EulerGraph::undirected); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
