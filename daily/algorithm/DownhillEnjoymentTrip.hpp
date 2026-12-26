#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownhillEnjoymentTrip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillEnjoymentTrip.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
inline std::pair<std::int64_t,int> best_downhill_trip(std::span<const std::int32_t> h,std::span<const std::pair<int,int>> roads,int start){
    using namespace transport_detail;int n=size(h.size());check(start>=0&&start<n);
    std::vector<std::vector<int>>g(n);for(auto [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}
    using I=std::int64_t;using P=std::pair<I,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    std::vector<I>d(n,std::numeric_limits<I>::max());d[start]=0;q.emplace(0,start);
    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;for(int v:g[u]){I step=std::max<I>(0,I(h[v])-h[u]);
        if(x+step<d[v]){d[v]=x+step;q.emplace(d[v],v);}}}
    P ans{0,start};for(int v=0;v<n;++v)if(d[v]!=std::numeric_limits<I>::max()){
        I score=I(h[start])-h[v]-d[v];if(score>ans.first||(score==ans.first&&v<ans.second))ans={score,v};}
    return ans;
}
} // namespace eez::daily
