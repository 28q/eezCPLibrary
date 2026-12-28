#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnrestrictedRoadWalkCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnrestrictedRoadWalkCounts.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct UnrestrictedRoadWalkCounts {
    struct Cell{bool infinite=false;std::uint32_t count=0;};
    static std::vector<std::vector<Cell>> table(int n,const std::vector<std::pair<int,int>>& arcs,std::uint32_t mod){
        using transport_detail::check;check(n>=0&&mod>0);
        std::vector<std::vector<unsigned char>> reach(n,std::vector<unsigned char>(n));
        std::vector<std::vector<int>> g(n);
        for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);reach[u][v]=1;}
        for(int k=0;k<n;++k)for(int u=0;u<n;++u)if(reach[u][k])
            for(int v=0;v<n;++v)reach[u][v]|=reach[k][v];
        std::vector<std::vector<Cell>> r(n,std::vector<Cell>(n));
        for(int k=0;k<n;++k)if(reach[k][k])for(int u=0;u<n;++u)if(reach[u][k])
            for(int v=0;v<n;++v)if(reach[k][v])r[u][v].infinite=true;
        std::vector<std::size_t> degree(n);std::vector<int> order;
        for(auto [u,v]:arcs)if(!reach[u][u]&&!reach[v][v])++degree[v];
        for(int v=0;v<n;++v)if(!reach[v][v]&&!degree[v])order.push_back(v);
        for(std::size_t i=0;i<order.size();++i)for(int v:g[order[i]])if(!reach[v][v]&&!--degree[v])order.push_back(v);
        for(int s:order){
            std::vector<std::uint32_t> dp(n);dp[s]=1%mod;
            for(int u:order)for(int v:g[u])if(!reach[v][v])dp[v]=static_cast<std::uint32_t>((std::uint64_t(dp[v])+dp[u])%mod);
            for(int v:order) if(s!=v && !r[s][v].infinite)r[s][v].count=dp[v];
        }
        return r;
    }
};
} // namespace eez::daily
