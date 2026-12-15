#include "../fast/graph/DynamicComponents.hpp"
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
using D = eez::fast::DynamicComponents<Sum>;

int main() {
    std::mt19937 rng(28084);
    for (int t = 0; t < 280; ++t) {
        const int n = 1+int(rng()%20);
        std::vector<long long> x(n);
        for (auto& v : x) v = int(rng()%101)-50;
        D d(x,Sum{});
        struct Edge { int u,v; bool active; };
        std::vector<Edge> edges;
        std::vector cnt(n,std::vector<int>(n));
        auto walk = [&](int v) {
            std::vector<int> q{v};
            std::vector<bool> seen(n);
            seen[v] = true;
            for (std::size_t i = 0; i < q.size(); ++i)
                for (int u = 0; u < n; ++u) if (cnt[q[i]][u] && !seen[u]) {
                    seen[u] = true;
                    q.push_back(u);
                }
            return seen;
        };
        for (int j = 0; j < 450; ++j) {
            const int v = int(rng()%n), u = int(rng()%n);
            unsigned k = edges.empty()?0:rng()%10;
            if (k < 3) {
                assert(d.insert(v,u) == int(edges.size()));
                edges.push_back({v,u,true});
                ++cnt[v][u]; ++cnt[u][v];
            } else if (k < 6) {
                unsigned z = rng()%edges.size();
                const auto e = edges[z];
                bool was_tree = d.tree_edge(int(z));
                assert(d.active(int(z)) == e.active);
                int replacement = -2;
                assert(d.erase(int(z),&replacement) == e.active);
                if (e.active) {
                    edges[z].active = false;
                    --cnt[e.u][e.v]; --cnt[e.v][e.u];
                }
                if (was_tree && walk(e.u)[e.v]) {
                    assert(replacement >= 0 && edges[replacement].active);
                    assert(d.tree_edge(replacement));
                } else assert(replacement == -1);
                assert(!d.active(int(z)) && !d.tree_edge(int(z)));
            } else if (k < 8) {
                const auto c = walk(v);
                Sum::action_type f{int(rng()%3)-1,int(rng()%21)-10};
                d.apply(v,f);
                for (int a = 0; a < n; ++a) if (c[a]) x[a] = f.a*x[a]+f.b;
            } else if (k == 8) d.set(v,x[v] = int(rng()%101)-50);
            else assert(d.connected(v,u) == walk(v)[u]);
            const auto c = walk(v);
            long long sum = 0;
            int size = 0;
            for (int a = 0; a < n; ++a) if (c[a]) { sum += x[a]; ++size; }
            assert(d.fold(v) == sum && d.component_size(v) == size && d.get(u) == x[u]);
            if (j%33 == 0) {
                std::vector<int> label(n);
                std::iota(label.begin(),label.end(),0);
                int parts = n;
                for (unsigned i = 0; i < edges.size(); ++i) if (d.tree_edge(int(i))) {
                    const auto e = edges[i];
                    assert(e.active && e.u != e.v && label[e.u] != label[e.v]);
                    int old = label[e.u], dest = label[e.v];
                    for (int& m : label) if (m == old) m = dest;
                    --parts;
                }
                assert(parts == d.components());
                for (const auto& e : edges) if (e.active) assert(label[e.u] == label[e.v]);
            }
        }
    }
    const int n = 1<<14;
    D d(std::vector<long long>(n,1),Sum{});
    std::vector<int> path(n);
    for (int i = 1; i < n; ++i) path[i] = d.insert(i-1,i);
    d.apply(0,{1,2});
    auto stress = [&](auto&& self,int l,int r)->void {
        if (r-l < 2) return;
        int m = (l+r)/2;
        int cross = d.insert(m-1,m);
        int inside = m-l >= 2 ? d.insert(m-1,l) : -1;
        int replacement = -1;
        assert(d.erase(path[m],&replacement) && replacement == cross);
        if (inside >= 0) assert(d.erase(inside));
        assert(d.erase(cross) && !d.connected(l,m));
        assert(d.fold(l) == 3LL*(m-l) && d.fold(m) == 3LL*(r-m));
        self(self,l,m); self(self,m,r);
    };
    stress(stress,0,n);
    assert(d.components() == n);
    try { (void)d.erase(-1); assert(false); } catch (const std::out_of_range&) {}
    try { (void)d.insert(0,n); assert(false); } catch (const std::out_of_range&) {}
    D empty({},Sum{});
    assert(empty.components() == 0);
}
