#include "../daily/graph/BipartiteMatchingAnalysis.hpp"

#include <cassert>
#include <cstdint>
#include <random>

using eez::daily::MatchingEdge;
using eez::daily::analyze_bipartite_matching;
using Edges=std::vector<std::pair<int,int>>;

static void check(int nl,int nr,const Edges& edges) {
    auto got=analyze_bipartite_matching(nl,nr,edges);
    int best=-1;
    std::uint64_t either=0,both=0;
    auto visit=[&](auto&& self,int u,unsigned occupied,int n,std::uint64_t mask) -> void {
        if(u==nl) {
            if(n>best) {best=n;either=both=mask;}
            else if(n==best) {either|=mask;both&=mask;}
            return;
        }
        self(self,u+1,occupied,n,mask);
        for(int id=0;id<int(edges.size());++id) {
            auto [a,b]=edges[id];
            if(a==u && ((occupied>>b)&1u)==0)
                self(self,u+1,occupied|(1u<<b),n+1,mask|(std::uint64_t(1)<<id));
        }
    };
    visit(visit,0,0,0,0);
    assert(int(got.matching.size())==best);
    std::vector<bool> left(nl),right(nr);
    for(int id:got.matching) {
        assert(0<=id && id<int(edges.size()));
        auto [u,v]=edges[id];
        assert(!left[u] && !right[v]);
        left[u]=right[v]=true;
    }
    assert(got.status.size()==edges.size());
    for(int id=0;id<int(edges.size());++id) {
        auto want=(both>>id)&1u ? MatchingEdge::forced :
                  (either>>id)&1u ? MatchingEdge::optional : MatchingEdge::never;
        assert(got.status[id]==want);
    }
}
int main() {
    for(int nl=0;nl<=3;++nl) for(int nr=0;nr<=3;++nr)
        for(int mask=0;mask<(1<<(nl*nr));++mask) {
            Edges edges;
            for(int i=0;i<nl;++i) for(int j=0;j<nr;++j)
                if((mask>>(i*nr+j))&1) edges.emplace_back(i,j);
            check(nl,nr,edges);
        }
    std::mt19937 rng(109722);
    for(int t=0;t<9000;++t) {
        int nl=rng()%6,nr=rng()%6,m=nl&&nr?rng()%18:0;
        Edges e;
        for(int j=0;j<m;++j) e.emplace_back(rng()%nl,rng()%nr);
        check(nl,nr,e);
    }
    const int n=100000;
    Edges long_path{{0,0},{0,n-1}};
    for(int u=1;u<n-1;++u) {
        long_path.emplace_back(u,u);
        long_path.emplace_back(u,u-1);
    }
    long_path.emplace_back(n-1,n-2);
    auto perfect=analyze_bipartite_matching(n,n,long_path);
    assert(int(perfect.matching.size())==n);
    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::forced)==n);
    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::never)==n-1);
    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::optional)==0);
    bool bad=false;
    try { const Edges e{{1,0}}; analyze_bipartite_matching(1,1,e); }
    catch(const std::out_of_range&) {bad=true;}
    assert(bad);
}
