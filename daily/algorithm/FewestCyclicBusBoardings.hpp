#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestCyclicBusBoardings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestCyclicBusBoardings.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <optional>
#include <queue>

namespace eez::daily {
inline std::optional<std::vector<int>> fewest_cyclic_bus_boardings(const std::vector<std::vector<int>>& routes,int source,int target){
    using namespace transport_detail;if(source==target)return std::vector<int>{};int n=size(routes.size());
    std::map<int,std::vector<int>>at;for(int i=0;i<n;++i)for(int v:routes[i])at[v].push_back(i);
    std::queue<int>q;std::vector<int>parent(n,-2);
    auto board=[&](int stop,int prev){auto it=at.find(stop);if(it==at.end())return;
        for(int bus:it->second)if(parent[bus]==-2){parent[bus]=prev;q.push(bus);}
        at.erase(it);};
    board(source,-1);while(!q.empty()){int b=q.front();q.pop();for(int s:routes[b]){
        if(s==target){std::vector<int>path;for(int i=b;i>=0;i=parent[i])path.push_back(i);std::reverse(path.begin(),path.end());return path;}
        board(s,b);}}
    return std::nullopt;
}
} // namespace eez::daily
