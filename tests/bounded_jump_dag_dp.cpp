#include "../fast/dp/BoundedJumpDAGDP.hpp"
#include <cassert>
#include <map>
#include <random>

using eez::fast::BoundedJumpDAGDP;

struct Cost { // non-default-constructible scalar
    long long w;
    explicit Cost(long long w) : w(w) {}
    friend bool operator==(const Cost&, const Cost&) = default;
};
template<bool Min>
struct Tropical {
    using value_type = Cost;
    Cost zero() const { return Cost(Min ? 999999999 : -999999999); }
    Cost one() const { return Cost(0); }
    Cost add(Cost a, Cost b) const { return Cost(Min ? std::min(a.w,b.w) : std::max(a.w,b.w)); }
    Cost mul(Cost a, Cost b) const { return a == zero() || b == zero() ? zero() : Cost(a.w+b.w); }
    Cost value(int i) const { return Cost(i); }
};
struct Mod {
    using value_type = int;
    int mod;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return (a+b)%mod; }
    int mul(int a,int b) const { return (a*b)%mod; }
    int value(int i) const { return (i%mod+mod)%mod; }
};

template<class S>
void oracle(S op) {
    using T = typename S::value_type;
    std::mt19937 rng(78235);
    for (int t=0; t<750; ++t) {
        const int n=1+rng()%22, w=1+rng()%29, b=1+rng()%37;
        std::vector<T> initial(n*w,op.zero()), seed(n,op.zero());
        std::map<std::pair<int,int>,T> edges;
        for (int u=0; u<n; ++u) {
            if (rng()%2) seed[u]=op.value(int(rng()%69)-34);
            for (int v=u+1; v<n && v-u<=w; ++v) if (rng()%3) {
                const T x=op.value(int(rng()%71)-35);
                edges.emplace(std::pair{u,v},x);
                initial[v*w+w-(v-u)]=x;
            }
        }
        BoundedJumpDAGDP p(n,w,initial,seed,op,b);
        auto expected=[&](int u,int target,bool seeded) {
            if (u>target) return op.zero();
            std::vector<T> f=seeded ? seed : std::vector<T>(n,op.zero());
            if (!seeded) f[u]=op.one();
            for (auto [edge,weight]:edges) {
                auto [v,z]=edge;
                f[z]=op.add(f[z],op.mul(f[v],weight));
            }
            return f[target];
        };
        for (int q=0; q<100; ++q) {
            const int v=rng()%n, u=rng()%n, choice=rng()%7;
            if (choice==0) {
                p.clear_in(v);
                std::erase_if(edges,[&](const auto& e) {return e.first.second==v;});
            } else if (choice==1) {
                p.clear_out(v);
                std::erase_if(edges,[&](const auto& e) {return e.first.first==v;});
            } else if (choice==2) {
                p.clear_incident(v);
                std::erase_if(edges,[&](const auto& e) {return e.first.first==v || e.first.second==v;});
            } else if (choice==3 || choice==4) {
                seed[v]=choice==3 ? op.zero() : op.value(int(rng()%43)-21);
                p.set_seed(v,seed[v]);
            } else if (u<v && v-u<=w) {
                if (choice==5) {
                    const T x=op.value(int(rng()%61)-30);
                    p.set_edge(u,v,x);
                    edges.insert_or_assign(std::pair{u,v},x);
                } else {
                    p.erase_edge(u,v);
                    edges.erase({u,v});
                }
            }
            assert(p.dp(v)==expected(0,v,true));
            assert(p.path(u,v)==expected(u,v,false));
            assert(p.path(v,v)==op.one());
        }
    }
}

// Boolean 2x2 matrices encode binary relations; multiplication need not commute.
struct Rel {
    using value_type = unsigned char;
    static value_type zero() {return 0;}
    static value_type one() {return 9;}
    static value_type add(value_type a,value_type b) {return a|b;}
    static value_type mul(value_type a,value_type b) {
        value_type c=0;
        for(int i=0;i<2;++i) for(int k=0;k<2;++k) if((a>>(2*i+k))&1)
            for(int j=0;j<2;++j) if((b>>(2*k+j))&1) c|=1<<(2*i+j);
        return c;
    }
};

int main() {
    oracle(Tropical<false>{});
    oracle(Tropical<true>{});
    oracle(Mod{97});
    for(int b:{1,2,5,32}) {
        BoundedJumpDAGDP p(10,2,Rel{},b);
        p.set_edge(1,3,2);
        p.set_edge(3,5,4);
        p.set_edge(5,7,Rel::one());
        p.set_edge(7,9,Rel::one());
        p.set_seed(1,Rel::one());
        assert(p.dp(9)==1 && p.path(1,9)==1);
        p.set_seed(5,8);
        assert(p.dp(9)==9 && p.path(1,9)==1);
        p.clear_incident(5);
        assert(p.dp(9)==0 && p.dp(5)==8 && p.path(1,9)==0);
    }

    auto fail=[](auto fn) {
        try { fn(); } catch(const std::logic_error&) {return;}
        assert(false);
    };
    BoundedJumpDAGDP empty(0,10,Mod{97});
    fail([&] { empty.dp(0); });
    fail([] { BoundedJumpDAGDP bad(-1,2,Mod{97}); });
    fail([] { BoundedJumpDAGDP bad(1,0,Mod{97}); });
    fail([] { BoundedJumpDAGDP bad(1,2,Mod{97},0); });
    fail([] { BoundedJumpDAGDP bad(2,2,std::vector<int>(2),{},Mod{97}); });
    fail([] { BoundedJumpDAGDP bad(2,2,{},std::vector<int>(1),Mod{97}); });
    fail([] { BoundedJumpDAGDP bad(1,std::numeric_limits<int>::max(),Mod{97}); });
    BoundedJumpDAGDP sparse(6,2,Mod{97},3);
    fail([&] { sparse.set_edge(1,1,1); });
    fail([&] { sparse.set_edge(2,1,1); });
    fail([&] { sparse.set_edge(0,3,1); });
    fail([&] { sparse.clear_out(-1); });
    fail([&] { sparse.path(4,6); });
    BoundedJumpDAGDP padded(2,7,std::vector<int>(14,1),{1,0},Mod{97},1);
    assert(padded.dp(1)==1 && padded.path(0,1)==1 && padded.path(1,0)==0);
}
