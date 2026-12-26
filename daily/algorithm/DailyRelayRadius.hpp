#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyRelayRadius.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyRelayRadius.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct DailyRelayRoad { int u,v;std::uint32_t length; };
inline std::vector<int> daily_relay_radius(int n,std::span<const DailyRelayRoad> roads,
             std::span<const int> seeds,std::span<const std::uint32_t> budgets) {
    using namespace transport_detail;check(n>=0);size(budgets.size());
    using Item=std::pair<std::uint64_t,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<>>;
    std::vector<std::vector<std::pair<int,std::uint32_t>>> adj(n);
    for(auto [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);adj[a].emplace_back(b,w);adj[b].emplace_back(a,w);}
    Heap future;std::vector<int> day(n,-1);
    for(int s:seeds){check(s>=0&&s<n);if(day[s]!=-1)continue;day[s]=0;
        for(auto [v,w]:adj[s])future.emplace(w,v);}
    for(std::size_t d=0;d<budgets.size();++d){
        const std::uint64_t limit=budgets[d];Heap today;
        while(!future.empty()&&future.top().first<=limit){today.push(future.top());future.pop();}
        while(!today.empty()){
            auto [cost,v]=today.top();today.pop();if(day[v]!=-1)continue;day[v]=static_cast<int>(d+1);
            for(auto [u,w]:adj[v])if(day[u]==-1){
                if(cost+w<=limit)today.emplace(cost+w,u);
                future.emplace(w,u);
            }
        }
    }
    return day;
}
} // namespace eez::daily
