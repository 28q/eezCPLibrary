#include "../fast/tree/FactorForest.hpp"
#include <cassert>
#include <random>

struct Mod {
    using value_type = int;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return (a+b)%11; }
    int mul(int a,int b) const { return a*b%11; }
};

template<int D> static void exercise(std::mt19937& rng) {
    using Forest = eez::fast::FactorForest<D,Mod>;
    using Row = typename Forest::Row;
    using Matrix = typename Forest::Matrix;
    const Mod op;
    constexpr int n = 6;
    auto row = [&]{
        Row a{};
        for (int& z : a) z = int(rng()%11);
        return a;
    };
    auto matrix = [&]{
        Matrix a{};
        for (auto& r : a) r = row();
        return a;
    };
    std::vector<Row> unary(n);
    for (Row& r : unary) r = row();
    Forest f(unary,op);
    std::vector adj(n,std::vector<std::optional<Matrix>>(n));
    auto component = [&](int v){
        std::vector<int> q{v};
        std::array<bool,n> seen{};
        seen[v] = true;
        for (std::size_t i = 0; i < q.size(); ++i)
            for (int u = 0; u < n; ++u) if (adj[q[i]][u] && !seen[u]) {
                seen[u] = true;
                q.push_back(u);
            }
        return q;
    };
    auto store = [&](int a,int b,Matrix w){
        adj[a][b] = w;
        for (int i = 0; i < D; ++i) for (int j = 0; j < i; ++j) std::swap(w[i][j],w[j][i]);
        adj[b][a] = w;
    };
    auto joint = [&](int v,int u)->std::optional<Matrix> {
        auto q = component(v);
        if (std::find(q.begin(),q.end(),u) == q.end()) return std::nullopt;
        int all = 1;
        for (int ignored : q) { (void)ignored; all *= D; }
        Matrix m{};
        std::array<int,n> x{};
        for (int s = 0; s < all; ++s) {
            int t = s,value = 1;
            for (int w : q) {
                x[w] = t%D;
                t /= D;
                value = op.mul(value,unary[w][x[w]]);
            }
            for (int a : q) for (int b : q) if (a < b && adj[a][b])
                value = op.mul(value,(*adj[a][b])[x[a]][x[b]]);
            int& z = m[x[v]][x[u]];
            z = op.add(z,value);
        }
        return m;
    };
    for (int it = 0; it < 160; ++it) {
        int a = int(rng()%n),b = int(rng()%n);
        if (it%5 == 0) {
            const auto q = component(a);
            const bool ok = std::find(q.begin(),q.end(),b) == q.end();
            auto w = matrix();
            assert(f.link(a,b,w) == ok);
            if (ok) store(a,b,w);
        } else if (it%5 == 1) {
            const bool ok = adj[a][b].has_value();
            assert(f.cut(a,b) == ok);
            adj[a][b].reset();
            adj[b][a].reset();
        } else if (it%5 == 2) {
            auto w = matrix();
            const bool ok = adj[a][b].has_value();
            assert(f.set_edge(a,b,w) == ok);
            if (ok) store(a,b,w);
        } else if (it%5 == 3) {
            f.set_vertex(a,unary[a] = row());
        } else {
            const bool ok = joint(a,b).has_value();
            assert(f.connected(a,b) == ok);
        }
        const int x = int(rng()%n), y = int(rng()%n);
        assert(f.joint(x,y) == joint(x,y));
        assert(f.joint(y,x) == joint(y,x));
        const auto all = *joint(x,x);
        Row r{};
        int z = 0;
        for (int i = 0; i < D; ++i) { r[i] = all[i][i]; z = op.add(z,r[i]); }
        assert(f.marginal(x) == r && f.total(x) == z);
    }
}

int main() {
    std::mt19937 rng(190229);
    for (int i = 0; i < 80; ++i) { exercise<2>(rng); exercise<3>(rng); }
    exercise<1>(rng);
    using F = eez::fast::FactorForest<2,Mod>;
    const int n = 50000;
    const F::Matrix w{F::Row{1,0},F::Row{0,1}};
    F f(std::vector<F::Row>(n,F::Row{1,1}),Mod{});
    for (int i = 1; i < n; ++i) assert(f.link(i,i-1,w));
    assert(f.joint(0,n-1) == w);
    assert(f.cut(1,0) && !f.connected(0,n-1));
    assert(!f.joint(0,n-1));
    assert(f.link(n-1,0,w) && f.joint(0,1) == w);
    bool bad = false;
    try { f.set_vertex(-1,F::Row{}); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
