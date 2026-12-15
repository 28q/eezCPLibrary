#include "../daily/graph/BipartiteEdgeColoring.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using Edge = std::pair<int, int>;
using eez::daily::color_bipartite_edges;

static int brute(int n, int m, const std::vector<Edge>& e) {
    for (unsigned width = 0; width <= e.size(); ++width) {
        std::vector<unsigned> l(n), r(m);
        const auto search = [&](const auto& self, std::size_t i, unsigned used) {
            if (i == e.size()) return true;
            const auto [u, v] = e[i];
            for (unsigned c = 0; c < width && c <= used; ++c) {
                const auto bit = 1U << c;
                if ((l[u] | r[v]) & bit) continue;
                l[u] ^= bit; r[v] ^= bit;
                if (self(self, i + 1, std::max(c + 1, used))) return true;
                l[u] ^= bit; r[v] ^= bit;
            }
            return false;
        };
        if (search(search, 0, 0)) return static_cast<int>(width);
    }
    return -1;
}

static int certify(int n, int m, const std::vector<Edge>& e) {
    std::vector<int> d(n), f(m);
    int delta = 0;
    for (auto [u, v] : e) delta = std::max(delta, std::max(++d[u], ++f[v]));
    const auto colors = color_bipartite_edges(n, m, e);
    assert(colors.colors == delta && colors.edge_colors.size() == e.size());
    for (int side : {0, 1}) {
        std::vector<Edge> witness;
        witness.reserve(e.size());
        for (std::size_t i = 0; i < e.size(); ++i) {
            const int c = colors.edge_colors[i];
            assert(0 <= c && c < delta);
            witness.emplace_back(side ? e[i].second : e[i].first, c);
        }
        std::sort(witness.begin(), witness.end());
        assert(std::adjacent_find(witness.begin(), witness.end()) == witness.end());
    }
    return colors.colors;
}

int main() {
    std::mt19937 rng(28804831);
    assert(certify(0, 0, {}) == 0 && certify(0, 100, {}) == 0);
    std::size_t checked = 0;
    for (int t = 0; t < 8800; ++t) {
        const int n = 1 + rng() % (t < 4000 ? 5 : 40);
        const int m = 1 + rng() % (t < 4000 ? 5 : 40);
        const unsigned k = rng() % (t < 4000 ? 11 : 201);
        std::vector<Edge> e;
        for (unsigned i = 0; i < k; ++i) e.emplace_back(rng() % n, rng() % m);
        std::shuffle(e.begin(), e.end(), rng);
        const int result = certify(n, m, e);
        if (t < 4000) assert(result == brute(n, m, e));
        checked += k;
    }
    assert(checked > 400000);
    std::vector<Edge> e(100000, {0, 0});
    assert(certify(1, 1, e) == 100000); // All parallel.
    for (int i = 0; i < 100000; ++i) e[i].second = i;
    assert(certify(1, 100000, e) == 100000); // Star.
    for (int i = 0; i < 100000; ++i) e[i] = {i / 2, (i + 1) / 2};
    assert(certify(50000, 50001, e) == 2); // Alternating chain.
    e.clear();
    constexpr int n = 997;
    for (int l = 0; l < n; ++l)
        for (int d = 0; d < 99; ++d) e.emplace_back(l, (l + d) % n);
    std::shuffle(e.begin(), e.end(), rng);
    assert(certify(n, n, e) == 99); // Odd-degree regular recursion.
    bool bad = false;
    try { (void)color_bipartite_edges(-1, 0, {}); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)color_bipartite_edges(0, 1, std::vector<Edge>{{0, 0}}); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
