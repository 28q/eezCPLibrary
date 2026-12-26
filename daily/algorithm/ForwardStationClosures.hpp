#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardStationClosures.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardStationClosures.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
inline std::vector<int> forward_station_closures(int n,std::span<const std::pair<int,int>> edges) {
    transport_detail::check(n>0); std::vector<std::vector<int>> out(n);
    for(auto [a,b]:edges) { transport_detail::check(0<=a && a<b && b<n); out[a].push_back(b); }
    std::vector<int> start(n,n),goal(n,n),res(n,-1); start[0]=0;goal.back()=0;
    for(int a=0;a<n;++a) if(start[a]<n) for(int b:out[a]) start[b]=std::min(start[b],start[a]+1);
    for(int a=n-1;a>=0;--a) for(int b:out[a]) if(goal[b]<n) goal[a]=std::min(goal[a],goal[b]+1);
    using Item=std::pair<int,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<>> candidates;
    for(int k=1;k<n-1;++k) {
        int a=k-1;
        if(start[a]<n) for(int b:out[a]) if(b>k && goal[b]<n)
            candidates.emplace(start[a]+1+goal[b],b);
        while(!candidates.empty() && candidates.top().second<=k) candidates.pop();
        if(!candidates.empty()) res[k]=candidates.top().first;
    }
    return res;
}
} // namespace eez::daily
