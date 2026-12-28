#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedAncestorPileGameAllRoots.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedAncestorPileGameAllRoots.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct FixedAncestorPileGameAllRoots {
    static std::vector<bool> first_wins(const std::vector<int>& p,const std::vector<std::uint64_t>& piles,int k){
        transport_detail::Tree t(p);transport_detail::check(k>0&&p.size()==piles.size());
        std::vector<bool> ans(t.n);if(k>=t.n)return ans;
        std::size_t m=2*std::size_t(k);using U=std::uint64_t;
        std::vector<std::vector<U>> down(t.n,std::vector<U>(m)),all(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it;down[u][0]^=piles[u];
            for(int v:t.child[u])for(std::size_t j=0;j<m;++j)down[u][(j+1)%m]^=down[v][j];}
        all[t.root]=down[t.root];for(int u:t.order){U x=0;for(std::size_t j=k;j<m;++j)x^=all[u][j];ans[u]=x!=0;
            for(int v:t.child[u]){all[v]=down[v];for(std::size_t j=0;j<m;++j)all[v][(j+1)%m]^=all[u][j]^down[v][(j+m-1)%m];}}
        return ans;
    }
};
} // namespace eez::daily
