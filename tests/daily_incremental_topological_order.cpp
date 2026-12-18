#include "../daily/graph/IncrementalTopologicalOrder.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    std::mt19937 rng(729015);
    for(int trial=0;trial<4300;++trial) {
        const int n=1+rng()%55;
        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));
        std::vector<std::vector<int>> adj(n);
        std::vector<int> perm(n);
        for(int v=0;v<n;++v)perm[v]=v;
        std::shuffle(perm.begin(),perm.end(),rng);
        std::vector<E> initial;
        for(int i=0;i+1<n;++i)if(rng()%4==0) {
            const int u=perm[i],v=perm[i+1+rng()%(n-i-1)];
            initial.emplace_back(u,v);g[u][v]=true;adj[u].push_back(v);
        }
        IncrementalTopologicalOrder a(n,initial);
        auto verify=[&]{
            std::vector<int> mark(n);
            for(int v:a.order())++mark[v];
            for(int v=0;v<n;++v) {
                assert(mark[v]==1 && a.order()[a.rank(v)]==v);
                for(int w:adj[v])assert(a.rank(v)<a.rank(w));
            }
        };
        verify();
        for(int q=0;q<110;++q) {
            const int u=rng()%n,v=rng()%n;
            std::vector<int> search{v};
            std::vector<bool> seen(n);seen[v]=true;
            for(std::size_t i=0;i<search.size();++i)
                for(int w:adj[search[i]])if(!seen[w]){seen[w]=true;search.push_back(w);}
            const std::vector<int> old(a.order().begin(),a.order().end());
            const auto x=a.insert(u,v);
            assert(x.accepted==!seen[u]);
            if(x.accepted) {
                if(!g[u][v])adj[u].push_back(v);
                g[u][v]=true;assert(x.cycle.empty());verify();
            } else {
                assert(std::equal(old.begin(),old.end(),a.order().begin()));
                assert(x.cycle.size()>=2 && x.cycle[0]==u && x.cycle[1]==v && x.cycle.back()==u);
                for(std::size_t i=1;i+1<x.cycle.size();++i)assert(g[x.cycle[i]][x.cycle[i+1]]);
            }
        }
    }
    constexpr int n=190000;
    std::vector<E> chain;
    for(int v=1;v<n;++v)if(v!=n/2)chain.emplace_back(v-1,v);
    IncrementalTopologicalOrder big(n,chain);
    assert(big.insert(n-1,0).accepted);
    for(int v=1;v<n;++v)if(v!=n/2)assert(big.rank(v-1)<big.rank(v));
    const auto x=big.insert(n/2-1,n/2);
    assert(!x.accepted && x.cycle.size()==n+1);
    try {
        IncrementalTopologicalOrder bad(2,std::vector<E>{ {0,1},{1,0} });
        assert(false);
    } catch(const std::invalid_argument&) {}
}
