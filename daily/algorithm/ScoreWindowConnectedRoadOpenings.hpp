#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <utility>

namespace eez::daily {
struct ScoreWindowConnectedRoadOpenings {
    struct Station{std::uint32_t low,high,gain;};
    static std::uint64_t count(const std::vector<Station>& stations,const std::vector<std::pair<int,int>>& roads,std::uint64_t goal) {
        using namespace transport_detail;int n=size(stations.size());if(n>20)throw std::length_error("at most 20 stations");
        std::vector<unsigned>adj(n);for(auto z:stations)check(z.low<=z.high);for(auto[u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);adj[u]|=1U<<v;adj[v]|=1U<<u;}
        unsigned lim=1U<<n;std::vector<U>ways(lim),sum(lim);std::vector<unsigned>border(lim);for(int v=0;v<n;++v)ways[1U<<v]=1;
        U total=0;for(unsigned s=1;s<lim;++s){int v=std::countr_zero(s);unsigned prev=s&(s-1);sum[s]=sum[prev]+stations[v].gain;border[s]=border[prev]|adj[v];
            if(sum[s]==goal)total+=ways[s];
            if(!ways[s]||sum[s]>goal)continue;
            for(unsigned can=border[s]&~s;can;can&=can-1){int u=std::countr_zero(can);if(sum[s]>=stations[u].low&&sum[s]<=stations[u].high)ways[s|(1U<<u)]+=ways[s];}}
        return total;
    }
};
} // namespace eez::daily
