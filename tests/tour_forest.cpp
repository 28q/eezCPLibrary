#include "../fast/tree/TourForest.hpp"
#include <cassert>
#include <numeric>
#include <random>

struct Sum {
    using value_type = long long;
    struct action_type { long long a,b; };
    long long identity() const { return 0; }
    long long combine(long long x,long long y) const { return x+y; }
    long long apply(action_type f,long long x,int n) const { return f.a*x+f.b*n; }
    action_type compose(action_type f,action_type g) const { return {f.a*g.a,f.a*g.b+f.b}; }
};

int main() {
    using F = eez::fast::TourForest<Sum>;
    std::mt19937 rng(86295);
    for (int t = 0; t < 320; ++t) {
        const int n = 1+int(rng()%27);
        std::vector<long long> x(n);
        for (auto& y : x) y = int(rng()%101)-50;
        F f(x,Sum{});
        std::vector g(n,std::vector<bool>(n));
        auto walk = [&](int v,int p = -1) {
            std::vector<int> q{v};
            std::vector<bool> seen(n);
            seen[v] = true;
            if (p != -1) seen[p] = true;
            for (std::size_t i = 0; i < q.size(); ++i) {
                for (int u = 0; u < n; ++u) if (g[q[i]][u] && !seen[u]) {
                    seen[u] = true;
                    q.push_back(u);
                }
            }
            return q;
        };
        for (int i = 0; i < 630; ++i) {
            int v = int(rng()%n), u = int(rng()%n);
            const int op = int(rng()%11);
            if (op == 1 || op == 5 || op == 6) {
                std::vector<int> adj;
                for (int a = 0; a < n; ++a) if (g[v][a]) adj.push_back(a);
                if (!adj.empty() && rng()%5) u = adj[rng()%adj.size()];
            }
            const Sum::action_type tag{int(rng()%3)-1,int(rng()%101)-50};
            if (op == 0 || op == 10) {
                auto all = walk(v);
                const bool same = std::find(all.begin(),all.end(),u) != all.end();
                assert(f.connected(v,u) == same);
                if (op == 0) {
                    assert(f.link(v,u) == !same);
                    if (!same) g[v][u] = g[u][v] = true;
                }
            } else if (op == 1) {
                assert(f.cut(v,u) == g[v][u]);
                g[v][u] = g[u][v] = false;
            } else if (op == 2) {
                f.set(v,x[v] = tag.b);
            } else if (op == 3 || op == 4) {
                auto all = walk(v);
                if (op == 3) {
                    f.apply(v,tag);
                    for (int a : all) x[a] = tag.a*x[a]+tag.b;
                }
                else {
                    long long z = 0;
                    for (int a : all) z += x[a];
                    assert(f.fold(v) == z && f.component_size(v) == int(all.size()));
                }
            } else if (op == 5 || op == 6) {
                const bool edge = g[v][u];
                if (op == 5) {
                    assert(f.apply_side(v,u,tag) == edge);
                    if (edge) for (int a : walk(v,u)) x[a] = tag.a*x[a]+tag.b;
                } else {
                    auto got = f.fold_side(v,u);
                    assert(got.has_value() == edge);
                    if (edge) {
                        auto all = walk(v,u);
                        long long z = 0;
                        for (int a : all) z += x[a];
                        assert(*got == z && f.side_size(v,u) == int(all.size()));
                    } else assert(f.side_size(v,u) == 0);
                }
            } else assert(f.get(v) == x[v]);
        }
    }
    const int n = 70000;
    F f(std::vector<long long>(n,1),Sum{});
    for (int i = 1; i < n; ++i) assert(f.link(i,i-1));
    assert(f.apply_side(n-1,n-2,{2,3}));
    f.apply(n/2,{3,1});
    assert(f.get(n-1) == 16 && f.get(0) == 4);
    for (int i = 0; i < 3000; ++i) {
        assert(f.cut(1,0));
        assert(f.fold(0) == 4 && !f.connected(0,1));
        f.apply(0,{0,4});
        assert(f.link(0,1));
    }
    assert(f.fold(n/2) == 4LL*(n-1)+16);
    bool bad = false;
    try { (void)f.fold_side(0,n); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
