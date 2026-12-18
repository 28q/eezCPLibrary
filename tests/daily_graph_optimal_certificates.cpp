#include "../daily/graph/ExactGraphColoring.hpp"
#include "../daily/graph/MinimumSpanningForestCount.hpp"
#include "../daily/graph/PosetChainDecomposition.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>

using P=std::pair<int,int>;
using namespace eez::daily;

static void check_coloring(int n,const std::vector<P>& es,int optimal) {
    const auto a=exact_graph_coloring(n,es);
    assert(a.color_count==optimal && int(a.color.size())==n);
    for (auto [u,v]:es) assert(a.color[u]!=a.color[v]);
    for (int c:a.color) assert(0<=c && c<a.color_count);
}

int main() {
    std::mt19937 rng(64622680);
    auto r=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<1450;++rep) {
        const int n=r(8),m=n ? r(13) : 0;
        std::vector<KruskalEdge> es;
        for (int i=0;i<m;++i) es.push_back({r(n),r(n),r(9)-4});
        auto connect=[](std::vector<int>& id,int u,int v) {
            const int a=id[u],b=id[v];
            if (a==b) return false;
            for (int& x:id) if (x==a) x=b;
            return true;
        };
        std::vector<int> initial(n);
        std::iota(initial.begin(),initial.end(),0);
        auto all=initial;
        int components=n;
        for (auto e:es) components-=int(connect(all,e.u,e.v));
        std::int64_t weight=std::numeric_limits<std::int64_t>::max();
        int count=0;
        for (unsigned mask=0;mask<(1u<<m);++mask) if (std::popcount(mask)==n-components) {
            auto id=initial;
            std::int64_t sum=0;
            bool forest=true;
            for (int i=0;i<m;++i) if (mask&(1u<<i)) {
                const auto e=es[i];
                if (!connect(id,e.u,e.v)) { forest=false; break; }
                sum+=e.weight;
            }
            if (!forest) continue;
            if (sum<weight) { weight=sum; count=0; }
            if (sum==weight) ++count;
        }
        const auto a=count_minimum_spanning_forests<ModInt<998244353>>(n,es);
        const auto b=count_minimum_spanning_forests<ModInt<2>>(n,es);
        assert(a.count.value()==unsigned(count) && a.components==components);
        assert(b.count.value()==unsigned(count%2) && b.components==components);
    }
    {
        std::vector<KruskalEdge> g;
        const int n=130;
        for (int a=0;a<n;++a) for (int b=0;b<a;++b) g.push_back({a,b,std::numeric_limits<std::int64_t>::min()});
        using Field=ModInt<998244353>;
        assert(count_minimum_spanning_forests<Field>(n,g).count==Field(n).pow(n-2));
    }
    for (int rep=0;rep<1150;++rep) {
        const int n=r(10);
        std::vector<P> es;
        std::vector<std::vector<bool>> reach(n,std::vector<bool>(n));
        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (r(3)==0) {
            es.emplace_back(u,v); reach[u][v]=true;
        }
        for (int k=0;k<n;++k) for (int u=0;u<n;++u) for (int v=0;v<n;++v)
            if (reach[u][k] && reach[k][v]) reach[u][v]=true;
        int maximum=0;
        for (unsigned mask=0;mask<(1u<<n);++mask) {
            bool good=true;
            for (int u=0;u<n;++u) if (mask&(1u<<u))
                for (int v=u+1;v<n;++v) if ((mask&(1u<<v)) && reach[u][v]) good=false;
            if (good) maximum=std::max(maximum,std::popcount(mask));
        }
        const auto a=decompose_reachability_poset(n,es);
        assert(int(a.chains.size())==maximum && int(a.maximum_antichain.size())==maximum);
        std::vector<bool> seen(n);
        for (const auto& c:a.chains) for (std::size_t i=0;i<c.size();++i) {
            assert(!seen[c[i]]); seen[c[i]]=true;
            if (i) assert(reach[c[i-1]][c[i]]);
        }
        assert(std::all_of(seen.begin(),seen.end(),[](bool x){return x;}));
        for (int u:a.maximum_antichain) for (int v:a.maximum_antichain)
            assert(!reach[u][v] && !reach[v][u]);
    }
    for (int rep=0;rep<1200;++rep) {
        const int n=r(11);
        std::vector<P> es;
        std::vector<unsigned> a(n);
        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (r(4)>r(4)) {
            es.emplace_back(u,v); a[u]|=1u<<v; a[v]|=1u<<u;
            if (r(5)==0) es.emplace_back(v,u); // Parallel inputs do not change coloring.
        }
        const unsigned all=(1u<<n)-1;
        std::vector<bool> independent(1u<<n); independent[0]=true;
        std::vector<int> dp(1u<<n,n);
        dp[0]=0;
        for (unsigned mask=1;mask<=all;++mask) {
            const unsigned bit=mask&-mask;
            const int x=std::countr_zero(bit);
            independent[mask]=independent[mask^bit] && !(a[x]&mask);
            for (unsigned sub=mask;sub;sub=(sub-1)&mask)
                if ((sub&bit) && independent[sub]) dp[mask]=std::min(dp[mask],dp[mask^sub]+1);
        }
        check_coloring(n,es,dp[all]);
    }
    {
        const int n=63;
        std::vector<P> odd,clique;
        for (int u=0;u<n;++u) {
            odd.emplace_back(u,(u+1)%n);
            for (int v=0;v<u;++v) clique.emplace_back(u,v);
        }
        check_coloring(n,odd,3);
        check_coloring(n,clique,n);
    }
}
