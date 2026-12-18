#include "../daily/graph/IncrementalBipartiteMatching.hpp"
#include <cassert>
#include <bit>
#include <random>

using namespace eez::daily;
int main() {
    std::mt19937 rng(170348);
    for(int trial=0;trial<5200;++trial) {
        const int L=1+rng()%10,R=1+rng()%9;
        IncrementalBipartiteMatching a(L,R);
        std::vector<unsigned> g(L);
        std::vector<std::pair<int,int>> edges;
        int preceding=0;
        for(int t=0;t<53;++t) {
            int u=rng()%L,v=rng()%R;
            g[u]|=1u<<v;
            const auto answer=a.insert(u,v);
            assert(answer.edge_id==edges.size());
            edges.emplace_back(u,v);
            std::vector<bool> dp(1<<R);dp[0]=true;
            for(int l=0;l<L;++l) {
                auto next=dp;
                for(unsigned mask=0;mask<dp.size();++mask)if(dp[mask])
                    for(unsigned opts=g[l]&~mask;opts;opts&=opts-1)next[mask|(opts&(~opts+1))]=true;
                dp=std::move(next);
            }
            int exact=0;
            for(unsigned mask=0;mask<dp.size();++mask)if(dp[mask]&&std::popcount(mask)>exact)
                exact=std::popcount(mask);
            assert(a.size()==exact && answer.grew==(exact>preceding));
            preceding=exact;
            int matching=0;
            for(int l=0;l<L;++l) {
                const int r=a.mate_left(l);
                const auto id=a.matched_edge(l);
                assert(bool(id)==(r>=0));
                if(r>=0) {
                    ++matching;assert(a.mate_right(r)==l && *id<edges.size());
                    assert((edges[*id]==std::pair{l,r}));
                }
            }
            assert(matching==exact);
            const auto cover=a.minimum_vertex_cover();
            unsigned lmask=0,rmask=0;
            for(int l:cover.left)lmask|=1u<<l;
            for(int r:cover.right)rmask|=1u<<r;
            assert(static_cast<int>(cover.left.size()+cover.right.size())==exact);
            for(auto [l,r]:edges)assert((lmask>>l&1)||(rmask>>r&1));
        }
    }
    constexpr int n=145000;
    IncrementalBipartiteMatching long_path(n,n);
    for(int u=1;u<n;++u)assert(long_path.insert(u,u-1).grew);
    for(int u=1;u<n;++u)assert(!long_path.insert(u,u).grew);
    assert(long_path.insert(0,0).grew && long_path.size()==n);
    for(int u=0;u<n;++u)assert(long_path.mate_left(u)==u);
    const auto cover=long_path.minimum_vertex_cover();
    assert(cover.left.size()==n && cover.right.empty());
}
