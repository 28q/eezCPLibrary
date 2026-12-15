#include "../fast/dp/HubDAG.hpp"
#include <array>
#include <cassert>
#include <map>
#include <random>

using eez::fast::HubDAG;

struct Mod {
    using value_type = int;
    int mod;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a, int b) const { return (a+b)%mod; }
    int sub(int a, int b) const { return (a-b+mod)%mod; }
    int mul(int a, int b) const { return (a*b)%mod; }
    int random(std::mt19937& rng) const { return rng()%mod; }
};

struct Matrix {
    using value_type = std::array<int,4>;
    using T = value_type;
    T zero() const { return {0,0,0,0}; }
    T one() const { return {1,0,0,1}; }
    T add(T a, T b) const {
        for (int i=0;i<4;++i) a[i]=(a[i]+b[i])%7;
        return a;
    }
    T sub(T a, T b) const {
        for (int i=0;i<4;++i) a[i]=(a[i]-b[i]+7)%7;
        return a;
    }
    T mul(T a, T b) const {
        T c{};
        for (int i=0;i<2;++i) for (int j=0;j<2;++j) for (int k=0;k<2;++k)
            c[2*i+j]=(c[2*i+j]+a[2*i+k]*b[2*k+j])%7;
        return c;
    }
    T random(std::mt19937& rng) const {
        T a;
        for (int& x:a) x=rng()%7;
        return a;
    }
};

template<class Ring>
void check(Ring op) {
    using G = HubDAG<Ring>;
    using T = typename G::T;
    std::mt19937 rng(991500);
    for (int trial=0;trial<600;++trial) {
        const int n=1+rng()%11;
        std::vector<bool> is_hub(n);
        std::vector<int> hubs;
        for (int i=0;i<n;++i) {
            is_hub[i] = trial%5==0 || (trial%5!=1 && rng()%3==0);
            if (is_hub[i]) hubs.push_back(i);
        }
        std::shuffle(hubs.begin(),hubs.end(),rng);
        std::vector<typename G::Edge> backbone;
        std::map<std::pair<int,int>,T> graph;
        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (!is_hub[u] && !is_hub[v] && rng()%2) {
            T sum=op.zero();
            for (unsigned j=1+rng()%3;j>0;--j) {
                T w=op.random(rng);
                backbone.push_back({u,v,w});
                sum=op.add(sum,w);
            }
            graph.emplace(std::pair{u,v},sum);
        }
        std::shuffle(backbone.begin(),backbone.end(),rng);
        G g(n,hubs,backbone,op);
        auto compare=[&] {
            for (int u=0;u<n;++u) {
                std::vector<T> f(n,op.zero());
                f[u]=op.one();
                // The map is ordered by source. Retain an independent static
                // and mutable model of the entire graph without cached transfers.
                for (auto [edge,w]:graph) {
                    auto [x,y]=edge;
                    f[y]=op.add(f[y],op.mul(f[x],w));
                }
                for (int v=0;v<n;++v) assert(g.path(u,v)==f[v]);
            }
        };
        compare();
        for (int q=0;q<36;++q) {
            int u=rng()%n,v=rng()%n;
            if (u>v) std::swap(u,v);
            unsigned type=rng()%5;
            if (type<3 && !hubs.empty()) {
                const int h=hubs[rng()%hubs.size()];
                if (type==0) g.clear_in(h);
                if (type==1) g.clear_out(h);
                if (type==2) g.clear_incident(h);
                std::erase_if(graph,[&](const auto& p) {
                    return (type!=0 && p.first.first==h) || (type!=1 && p.first.second==h);
                });
            } else if (u<v && (is_hub[u] || is_hub[v])) {
                if (type==3) {
                    g.erase_edge(u,v);
                    graph.erase({u,v});
                } else {
                    const auto val=op.random(rng);
                    g.set_edge(u,v,val);
                    graph.insert_or_assign(std::pair{u,v},val);
                }
            }
            compare();
        }
    }
}

int main() {
    check(Mod{29});
    check(Matrix{});

    const Matrix op;
    using G = HubDAG<Matrix>;
    const Matrix::T a{0,1,0,0}, b{0,0,1,0};
    assert(op.mul(a,b)!=op.mul(b,a));
    G chain(5,{1,3},{{2,4,a},{0,2,b},{0,2,b}},op);
    assert(chain.path(0,4)==op.mul(op.add(b,b),a));
    chain.set_edge(0,1,a);
    chain.set_edge(1,2,b);
    chain.set_edge(2,3,op.one());
    chain.set_edge(3,4,op.one());
    assert(chain.path(0,3)==op.add(op.add(b,b),op.mul(a,b)));
    chain.set_edge(1,3,op.one());
    const auto into_2=op.add(op.add(b,b),op.mul(a,b));
    const auto into_3=op.add(a,into_2);
    assert(chain.path(0,3)==into_3);
    assert(chain.path(0,4)==op.add(op.mul(into_2,a),into_3));
    chain.clear_out(3);
    assert(chain.path(0,3)==into_3);
    assert(chain.path(0,4)==op.mul(into_2,a));
    chain.clear_in(3);
    assert(chain.path(0,3)==op.zero());
    assert(chain.path(0,4)==op.mul(op.add(op.add(b,b),op.mul(a,b)),a));

    auto rejects = [](auto f) {
        try { f(); } catch (const std::logic_error&) { return; }
        assert(false);
    };
    HubDAG empty(0,{}, {},Mod{29});
    rejects([&] { empty.path(0,0); });
    rejects([] { HubDAG bad(-1,{}, {},Mod{29}); });
    rejects([] { HubDAG bad(3,{1,1}, {},Mod{29}); });
    rejects([] { HubDAG bad(3,{4}, {},Mod{29}); });
    rejects([] { HubDAG bad(3,{1}, {{2,0,1}},Mod{29}); });
    rejects([] { HubDAG bad(3,{1}, {{0,1,1}},Mod{29}); });
    rejects([] { HubDAG bad(3,{1}, {{1,2,1}},Mod{29}); });
    rejects([] { HubDAG bad(3,{1}, {{0,3,1}},Mod{29}); });
    rejects([&] { chain.set_edge(0,2,a); });
    rejects([&] { chain.set_edge(1,1,a); });
    rejects([&] { chain.set_edge(3,1,a); });
    rejects([&] { chain.set_edge(-1,1,a); });
    rejects([&] { chain.clear_incident(2); });
}
