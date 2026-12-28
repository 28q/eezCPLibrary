#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscountStoreRoundTrip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountStoreRoundTrip.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <bit>
#include <map>

namespace eez::daily {
struct DiscountStoreRoundTrip {
    struct Road {int u,v; std::uint32_t cost;};
    struct Deal {int store; std::uint32_t saving;};
    static std::uint64_t maximum(int n,const std::vector<Road>& roads,int home,const std::vector<Deal>& deals) {
        using transport_detail::check; using U=std::uint64_t;
        check(home>=0 && home<n); WeightedDigraph g(n);
        for(auto [u,v,c]:roads) {check(u>=0 && u<n && v>=0 && v<n); g[u].push_back({v,c});g[v].push_back({u,c});}
        std::map<int,U> price; U total=0;
        for(auto [v,a]:deals) {check(v>=0 && v<n);total=transport_detail::add(total,a);if(a)price[v]+=a;}
        U fixed=price[home];price.erase(home);check(price.size()<=18);
        int k=static_cast<int>(price.size()); if(!k)return fixed;
        std::vector<int> stops{home};std::vector<U> save;
        for(auto [v,a]:price){stops.push_back(v);save.push_back(a);}
        const U inf=std::numeric_limits<U>::max();check(total<inf);
        std::vector<std::vector<U>> d(k+1,std::vector<U>(k+1,inf));
        for(int i=0;i<=k;++i){auto p=dijkstra(g,stops[i]);for(int j=0;j<=k;++j) if(p.dist[stops[j]]) d[i][j]=*p.dist[stops[j]];}
        int m=1<<k;std::vector<U> dp(std::size_t(m)*k,inf),discount(m);
        auto at=[&](int mask,int j)->U&{return dp[std::size_t(mask)*k+j];};
        for(int j=0;j<k;++j) at(1<<j,j)=d[0][j+1];
        U best=fixed;
        for(int mask=1;mask<m;++mask){
            int b=std::countr_zero(static_cast<unsigned>(mask));discount[mask]=discount[mask^(1<<b)]+save[b];
            for(int j=0;j<k;++j) if((mask>>j&1) && at(mask,j)<=total) {
                U c=at(mask,j),budget=fixed+discount[mask];
                if(c<=budget && d[j+1][0]<=budget-c)best=std::max(best,budget-c-d[j+1][0]);
                for(int l=0;l<k;++l) if(!(mask>>l&1) && d[j+1][l+1]<=total-c)
                    at(mask|(1<<l),l)=std::min(at(mask|(1<<l),l),c+d[j+1][l+1]);
            }
        }
        return best;
    }
};
} // namespace eez::daily
