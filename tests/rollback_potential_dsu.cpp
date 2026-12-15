#include "../daily/data-structure/RollbackPotentialDSU.hpp"
#include "../daily/algorithm/OfflineLifetimes.hpp"

#include <array>
#include <cassert>
#include <queue>
#include <random>

using Perm=std::array<int,3>;
static constexpr Perm id{0,1,2};
static Perm mul(Perm a,Perm b) {
    return {a[b[0]],a[b[1]],a[b[2]]};
}
static Perm inv(Perm a) {
    Perm b{};
    for(int i=0;i<3;++i) b[a[i]]=i;
    return b;
}
using DSU=eez::daily::RollbackPotentialDSU<Perm,decltype(&mul),decltype(&inv)>;
struct Constraint { int u,v; Perm x; };
static void compare(const DSU& d,int n,const std::vector<Constraint>& constraints) {
    std::vector<std::vector<std::pair<int,Perm>>> g(n);
    for(auto [u,v,x]:constraints) {
        g[v].emplace_back(u,x);
        g[u].emplace_back(v,inv(x));
    }
    bool good=true;
    for(int v=0;v<n;++v) {
        std::vector<std::optional<Perm>> val(n);
        std::queue<int> q;
        val[v]=id; q.push(v);
        bool valid=true;
        while(!q.empty()) {
            int p=q.front(); q.pop();
            for(auto [u,x]:g[p]) {
                auto want=mul(*val[p],x);
                if(!val[u]) { val[u]=want; q.push(u); }
                else valid &= *val[u]==want;
            }
        }
        good &= valid;
        assert(d.component_consistent(v)==valid);
        for(int u=0;u<n;++u) {
            assert(d.connected(u,v)==val[u].has_value());
            assert(d.relation(u,v)==(valid?val[u]:std::nullopt));
        }
    }
    assert(d.consistent()==good);
}
struct ActiveState {
    DSU d;
    int n;
    const std::vector<Constraint>& constraints;
    const std::vector<std::vector<Constraint>>& active;
    std::size_t snapshot() const { return d.snapshot(); }
    void rollback(std::size_t k) { d.rollback(k); }
    void apply(int i) { auto [u,v,x]=constraints[i]; d.impose(u,v,x); }
    void answer(int t) const { compare(d,n,active[t]); }
};
int main() {
    std::mt19937 rng(167283);
    const std::array<Perm,6> perms{Perm{0,1,2},Perm{0,2,1},Perm{1,0,2},
                                   Perm{1,2,0},Perm{2,0,1},Perm{2,1,0}};
    for(int t=0;t<420;++t) {
        int n=1+rng()%10;
        DSU d(n,id,mul,inv);
        std::vector<Constraint> constraints;
        std::vector<std::pair<std::size_t,std::size_t>> tokens;
        for(int q=0;q<100;++q) {
            if(q%5==0) tokens.emplace_back(d.snapshot(),constraints.size());
            if(q%4==0 && !tokens.empty()) {
                auto j=rng()%tokens.size();
                auto [a,b]=tokens[j];
                d.rollback(a);
                constraints.resize(b);
                tokens.resize(j+1);
            } else {
                Constraint c{int(rng()%n),int(rng()%n),perms[rng()%6]};
                constraints.push_back(c);
                const bool ok=d.impose(c.u,c.v,c.x);
                assert(ok==d.component_consistent(c.u));
            }
            compare(d,n,constraints);
        }
        if(t%3==0) {
            std::vector<eez::daily::Lifetime> lives;
            std::vector<std::vector<Constraint>> active(16);
            for(int i=0;i<int(constraints.size());++i) {
                int l=rng()%16,r=l+1+rng()%(16-l);
                lives.push_back({l,r,i});
                for(int j=l;j<r;++j) active[j].push_back(constraints[i]);
            }
            ActiveState s{DSU(n,id,mul,inv),n,constraints,active};
            eez::daily::run_lifetimes(16,lives,s);
            assert(s.d.consistent() && s.d.snapshot()==0);
        }
    }
}
