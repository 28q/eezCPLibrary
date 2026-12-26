#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AssignedRoadPricesThreeStop.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AssignedRoadPricesThreeStop.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::uint64_t> assigned_road_prices_three_stop(int n,const std::vector<std::pair<int,int>>&road,
    std::vector<std::uint32_t>price,int a,int b,int c){
    using namespace transport_detail;check(road.size()==price.size()&&a>=0&&a<n&&b>=0&&b<n&&c>=0&&c<n);size(road.size());std::vector<std::vector<int>>g(n);
    for(auto[u,v]:road){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}
    auto bfs=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return d;};
    auto da=bfs(a),db=bfs(b),dc=bfs(c);std::sort(price.begin(),price.end());std::vector<U>pref(price.size()+1);
    for(std::size_t i=0;i<price.size();++i)pref[i+1]=pref[i]+price[i];
    std::optional<U>ans;for(int v=0;v<n;++v)if(da[v]>=0&&db[v]>=0&&dc[v]>=0){U len=U(da[v])+db[v]+dc[v];if(len>price.size())continue;
        U x=pref[db[v]]+pref[static_cast<std::size_t>(len)];if(!ans||x<*ans)ans=x;}
    return ans;
}
} // namespace eez::daily
