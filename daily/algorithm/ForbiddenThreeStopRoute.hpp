#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenThreeStopRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenThreeStopRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <list>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<int>> forbidden_three_stop_route(int n,const std::vector<std::pair<int,int>>& roads,
    std::vector<std::array<int,3>> forbidden,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>neighbors(n);
    for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);neighbors[a].push_back(b);neighbors[b].push_back(a);}
    for(auto tr:forbidden)for(int v:tr)check(v>=0&&v<n);
    std::sort(forbidden.begin(),forbidden.end());std::vector<std::list<int>>unseen(n);
    for(int i=0;i<n;++i){auto& a=neighbors[i];std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());unseen[i].assign(a.begin(),a.end());}
    struct Rec{int prev,u;std::size_t parent;};constexpr auto none=std::numeric_limits<std::size_t>::max();std::vector<Rec>visit{{-1,s,none}};
    for(std::size_t j=0;j<visit.size();++j){auto [p,u,parent]=visit[j];(void)parent;if(u==t){std::vector<int>route;
            for(auto i=j;i!=none;i=visit[i].parent)route.push_back(visit[i].u);
            std::reverse(route.begin(),route.end());return route;}
        for(auto it=unseen[u].begin();it!=unseen[u].end();){int v=*it;
            if(std::binary_search(forbidden.begin(),forbidden.end(),std::array<int,3>{p,u,v})){++it;continue;}
            it=unseen[u].erase(it);visit.push_back({u,v,j});}}
    return std::nullopt;
}
} // namespace eez::daily
