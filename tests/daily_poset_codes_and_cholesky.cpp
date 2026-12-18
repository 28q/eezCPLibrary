#include "../daily/linear-algebra/CholeskyFactor.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/PosetZetaPlan.hpp"
#include "../daily/math/UnlabeledTreeCounts.hpp"
#include "../daily/optimization/LengthLimitedPrefixCode.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::size_t;
using R=long double;
using V=std::vector<R>;
using M=std::vector<V>;

int main() {
    std::mt19937_64 rng(124585);
    for(int it=0;it<1600;++it) {
        const I n=rng()%10,depth=rng()%8;
        std::vector<U> w(n);
        for(auto& x:w) x=rng()%17;
        const auto got=length_limited_prefix_code<U>(w,depth);
        auto sorted=w;
        std::sort(sorted.rbegin(),sorted.rend());
        auto want=std::numeric_limits<U>::max();
        const auto dfs=[&](auto&& self,I i,I first,U cap,U cost)->void {
            if(i==n) { want=std::min(want,cost);return; }
            for(I d=first;d<=depth;++d) {
                const auto width=U{1}<<(depth-d);
                if(width<=cap) self(self,i+1,d,cap-width,cost+d*sorted[i]);
            }
        };
        if(n<=1) want=0;
        else dfs(dfs,0,1,U{1}<<depth,0);
        assert(bool(got)==(want!=std::numeric_limits<U>::max()));
        if(got) {
            assert(got->weighted_length==want);
            U cost=0,used=0;
            for(I i=0;i<n;++i) {
                const auto d=got->lengths[i];
                assert(d<=depth && (d>0 || n<=1));
                cost+=w[i]*d;used+=U{1}<<(depth-d);
            }
            assert(cost==want && used<=(U{1}<<depth));
        }
    }
    for(int it=0;it<25;++it) {
        std::vector<U> weights(250);
        std::priority_queue<U,std::vector<U>,std::greater<U>> heap;
        for(auto& w:weights) { w=rng()%9999;heap.push(w); }
        U huffman=0;
        while(heap.size()>1) {
            const U a=heap.top();heap.pop();
            const U b=heap.top();heap.pop();
            heap.push(a+b);huffman+=a+b;
        }
        assert(length_limited_prefix_code<U>(weights,250)->weighted_length==huffman);
    }

    for(int it=0;it<750;++it) {
        const I n=rng()%45;
        using F=ModInt<8>;
        std::vector<F> f(n),lo(n),up(n);
        std::vector<std::vector<I>> edges(n);
        std::vector<std::vector<bool>> closure(n,std::vector<bool>(n));
        for(I i=0;i<n;++i) {
            f[i]=F(rng());
            closure[i][i]=true;
            for(I j=i+1;j<n;++j) if(rng()%8==0) {
                edges[i].push_back(j);
                if(rng()%3==0) edges[i].push_back(j);
                closure[i][j]=true;
            }
        }
        for(I k=0;k<n;++k) for(I i=0;i<n;++i) for(I j=0;j<n;++j)
            closure[i][j]=closure[i][j] || (closure[i][k] && closure[k][j]);
        const PosetZetaPlan plan(edges);
        for(I i=0;i<n;++i) for(I j=0;j<n;++j) {
            assert(plan.less(i,j)==(i!=j && closure[i][j]));
            if(closure[i][j]) { lo[j]+=f[i];up[i]+=f[j]; }
        }
        assert(plan.lower_zeta<F>(f)==lo && plan.lower_mobius<F>(lo)==f);
        assert(plan.upper_zeta<F>(f)==up && plan.upper_mobius<F>(up)==f);
    }
    {
        std::vector<std::vector<I>> edges(193);
        for(I i=0;i+1<edges.size();++i) edges[i].push_back(i+1);
        const PosetZetaPlan plan(edges);
        const auto z=plan.upper_zeta<int>(std::vector<int>(193,1));
        for(I i=0;i<193;++i) assert(z[i]==static_cast<int>(193-i));
    }

    {
        const auto counts=unlabeled_tree_counts<U>(22);
        const auto mod=unlabeled_tree_counts<ModInt<101>>(22);
        for(I i=0;i<=22;++i) {
            assert(mod.rooted[i]==ModInt<101>(counts.rooted[i]));
            assert(mod.unrooted[i]==ModInt<101>(counts.unrooted[i]));
        }
        for(I n=1;n<=7;++n) {
            U pmax=1;
            for(I i=2;i<n;++i) pmax*=n;
            std::set<std::string> rooted,unrooted;
            for(U code=0;code<pmax;++code) {
                std::vector<I> deg(n,1),prufer(n>1?n-2:0);
                U q=code;
                for(auto& v:prufer) { v=q%n;q/=n;++deg[v]; }
                std::vector<std::vector<I>> g(n);
                for(auto v:prufer) {
                    const auto x=static_cast<I>(std::find(deg.begin(),deg.end(),I{1})-deg.begin());
                    g[x].push_back(v);g[v].push_back(x);--deg[x];--deg[v];
                }
                if(n>1) {
                    I a=n,b=n;
                    for(I i=0;i<n;++i) if(deg[i]==1) { if(a==n) a=i;else b=i; }
                    assert(a<n && b<n);
                    g[a].push_back(b);g[b].push_back(a);
                }
                const auto key=[&](auto&& self,I v,I p)->std::string {
                    std::vector<std::string> children;
                    for(auto x:g[v]) if(x!=p) children.push_back(self(self,x,v));
                    std::sort(children.begin(),children.end());
                    std::string s="(";
                    for(const auto& x:children) s+=x;
                    return s+")";
                };
                std::string best;
                for(I root=0;root<n;++root) {
                    const auto s=key(key,root,n);
                    rooted.insert(s);
                    if(best.empty() || s<best) best=s;
                }
                unrooted.insert(best);
            }
            assert(counts.rooted[n]==rooted.size() && counts.unrooted[n]==unrooted.size());
        }
        assert(counts.rooted[10]==719 && counts.unrooted[10]==106);
    }

    const auto check=[](const CholeskyFactor& c,const M& a) {
        const auto& l=c.lower();
        for(I i=0;i<c.size();++i) for(I j=0;j<c.size();++j) {
            R v=0;
            for(I k=0;k<=std::min(i,j);++k) v+=l[i][k]*l[j][k];
            assert(std::abs(v-a[i][j])<1e-10L);
        }
    };
    for(int it=0;it<700;++it) {
        const I n=1+rng()%15;
        M z(n,V(n)),a=z;
        V rhs(n),v(n),x(n);
        for(auto& row:z) for(auto& z0:row) z0=static_cast<int>(rng()%9)-4;
        for(I i=0;i<n;++i) {
            x[i]=static_cast<int>(rng()%17)-8;
            v[i]=static_cast<int>(rng()%13)-6;
            for(I j=0;j<n;++j) a[i][j]=std::inner_product(z[i].begin(),z[i].end(),z[j].begin(),R(i==j?n:0));
        }
        CholeskyFactor c(a);
        check(c,a);
        for(I i=0;i<n;++i) rhs[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),R(0));
        const auto s=c.solve(rhs);
        for(I i=0;i<n;++i) assert(std::abs(x[i]-s[i])<1e-11L);
        auto update=a;
        for(I i=0;i<n;++i) for(I j=0;j<n;++j) update[i][j]+=v[i]*v[j];
        assert(c.rank_one_change(v));check(c,update);
        assert(c.rank_one_change(v,true));check(c,a);
        const auto before=c.lower();
        for(I i=0;i<n;++i) v[i]=2*before[i][0];
        assert(!c.rank_one_change(v,true) && c.lower()==before);
    }
    {
        const CholeskyFactor c({ {4,0},{0,9} });
        assert(std::abs(c.log_determinant()-std::log(36.0L))<1e-15L);
        bool reject=false;
        try { (void)CholeskyFactor({ {1,2},{2,1} }); }
        catch(const std::domain_error&) { reject=true; }
        assert(reject);
    }
}
