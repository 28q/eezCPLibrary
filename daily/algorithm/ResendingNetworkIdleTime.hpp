#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResendingNetworkIdleTime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ResendingNetworkIdleTime.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::uint64_t resending_network_idle_time(int n,const std::vector<std::pair<int,int>>& edges,const std::vector<std::uint32_t>& patience){
    using namespace transport_detail;check(n>0 && size(patience.size())==n && !patience[0]);
    std::vector<std::vector<int>> g(n);for(auto [u,v]:edges){check(u>=0 && u<n && v>=0 && v<n);g[u].push_back(v);g[v].push_back(u);}
    std::vector<int> q{0},d(n,-1);d[0]=0;
    for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}
    check(size(q.size())==n);U end=0;
    for(int i=1;i<n;++i){check(patience[i]>0);U r=U(2)*d[i],a=patience[i];end=std::max(end,(r-1)/a*a+r+1);}
    return end;
}
} // namespace eez::daily
