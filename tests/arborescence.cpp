#include "../daily/graph/arborescence_weights.hpp"
#include <algorithm>
#include <cassert>
#include <random>

using namespace eez::daily;

// Frequent cancellations, including cases where the only convenient root vanishes.
struct F {
    int x;
    F(int a) : x((a % 5 + 5) % 5) {}
    F& operator+=(F b) { return *this = x + b.x; }
    F& operator-=(F b) { return *this = x - b.x; }
    F& operator*=(F b) { return *this = x * b.x; }
    friend F operator-(F a, F b) { return a -= b; }
    friend F operator*(F a, F b) { return a *= b; }
    friend bool operator==(F, F) = default;
    F inv() const { assert(x); return x * x * x; }
};

using Matrix = std::vector<std::vector<F>>;
using Edges = std::vector<std::tuple<int, int, F>>;

// Leibniz formula on each deleted-column matrix, independent of elimination.
void check_minors(const Matrix& a) {
    const int m = a.size();
    const auto y = signed_maximal_minors(a);
    assert(int(y.size()) == m + 1);
    for (int skip = 0; skip <= m; ++skip) {
        std::vector<int> p;
        for (int j = 0; j <= m; ++j) if (j != skip) p.push_back(j);
        F det = 0;
        do {
            int parity = (m + skip) % 2;
            F term = 1;
            for (int i = 0; i < m; ++i) {
                term *= a[i][p[i]];
                for (int j = 0; j < i; ++j) parity ^= p[j] > p[i];
            }
            det += parity ? F(0) - term : term;
        } while (std::next_permutation(p.begin(), p.end()));
        assert(y[skip] == det);
    }
}

// Choose one outgoing edge for each non-root and trace every path.
void check_graph(int n, const Edges& edges) {
    std::vector<F> expected(n, 0);
    std::vector<int> next(n);
    for (int r = 0; r < n; ++r) {
        auto visit = [&](auto&& self, int i, F product) -> void {
            if (i == n) {
                for (int u = 0; u < n; ++u) {
                    int v = u;
                    for (int k = 0; k < n && v != r; ++k) v = next[v];
                    if (v != r) return;
                }
                expected[r] += product;
            } else if (i == r) {
                self(self, i + 1, product);
            } else {
                for (auto [u, v, w] : edges) if (u == i) {
                    next[u] = v;
                    self(self, i + 1, product * w);
                }
            }
        };
        visit(visit, 0, 1);
    }
    assert(arborescence_weights(n, edges) == expected);
}

int main() {
    check_minors({});
    check_minors({{0, 0, 1}, {0, 1, 2}});
    check_minors({{1, 2, 3}, {2, 4, 6}});
    check_graph(0, {});
    check_graph(1, {{0, 0, 2}});
    check_graph(2, {{0, 1, -2}, {0, 1, 6}, {1, 0, 2}, {1, 0, 3}, {0, 0, 1}});
    check_graph(4, {{0, 1, 2}, {1, 0, 1}, {2, 3, 1}, {3, 2, 1}});
    check_graph(3, {{2, 1, 2}, {1, 0, 4}});
    check_graph(2, {{0, 1, 2}, {0, 1, 3}, {1, 0, 4}});
    std::mt19937 rng(314159);
    for (int t = 0; t < 1500; ++t) {
        int m = rng() % 7;
        Matrix a(m, std::vector<F>(m + 1, 0));
        for (auto& row : a) for (F& v : row) v = int(rng() % 5);
        check_minors(a);
        int n = 1 + rng() % 6;
        Edges edges;
        for (int e = rng() % 16; e > 0; --e)
            edges.emplace_back(rng() % n, rng() % n, int(rng() % 5));
        check_graph(n, edges);
    }
    auto rejects = [](auto f) {
        try { f(); } catch (const std::invalid_argument&) { return; }
        assert(false);
    };
    rejects([] { signed_maximal_minors(Matrix{{1}}); });
    rejects([] { arborescence_weights(-1, Edges{}); });
    rejects([] { arborescence_weights(0, Edges{{0, 0, 0}}); });
    rejects([] { arborescence_weights(2, Edges{{0, -1, 1}}); });
}
