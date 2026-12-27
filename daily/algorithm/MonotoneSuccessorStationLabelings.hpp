#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSuccessorStationLabelings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSuccessorStationLabelings.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct MonotoneSuccessorStationLabelings {
    static std::uint32_t count(std::span<const int> next,int levels,std::uint32_t mod=998244353){
        using namespace transport_detail;int n=size(next.size());check(levels>=0&&mod>0);std::vector<int>d(n),q;for(int u:next){check(0<=u&&u<n);++d[u];}
        if(!n||!levels)return n?0:1%mod;
        std::vector<std::vector<std::uint32_t>> ways(n,std::vector<std::uint32_t>(levels,1%mod));
        for(int u=0;u<n;++u)if(!d[u])q.push_back(u);
        for(std::size_t i=0;i<q.size();++i){int u=q[i],v=next[u];U sum=0;for(int j=0;j<levels;++j){
                sum=(sum+ways[u][j])%mod;ways[v][j]=static_cast<std::uint32_t>(U(ways[v][j])*sum%mod);}
            if(!--d[v])q.push_back(v);}
        U ans=1%mod;for(int u=0;u<n;++u)if(d[u]){std::vector<std::uint32_t> product(levels,1%mod);int v=u;do{
                for(int j=0;j<levels;++j)product[j]=static_cast<std::uint32_t>(U(product[j])*ways[v][j]%mod);
                d[v]=0;v=next[v];}while(v!=u);U sum=0;for(auto x:product)sum=(sum+x)%mod;ans=ans*sum%mod;}
        return static_cast<std::uint32_t>(ans);
    }
};
} // namespace eez::daily
