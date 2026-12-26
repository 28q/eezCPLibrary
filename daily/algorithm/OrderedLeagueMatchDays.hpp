#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedLeagueMatchDays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLeagueMatchDays.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<std::vector<std::pair<int,int>>>> ordered_league_match_days(const std::vector<std::vector<int>>& order){
    using namespace transport_detail;int n=size(order.size());std::vector<int>seen(n,-1),pos(n);
    for(int i=0;i<n;++i){check(size(order[i].size())==n-1);for(int v:order[i]){check(v>=0&&v<n&&v!=i&&seen[v]!=i);seen[v]=i;}}
    using P=std::pair<int,int>;std::vector<std::vector<P>>days;std::vector<P>today;std::vector<bool>booked(n);
    auto ready=[&](int u){if(booked[u]||pos[u]==n-1)return;int v=order[u][pos[u]];
        if(pos[v]<n-1&&order[v][pos[v]]==u){booked[u]=booked[v]=true;today.emplace_back(std::min(u,v),std::max(u,v));}};
    for(int i=0;i<n;++i)ready(i);
    while(!today.empty()){days.push_back(std::move(today));today.clear();
        for(auto[u,v]:days.back()){++pos[u];++pos[v];booked[u]=booked[v]=false;}
        for(auto[u,v]:days.back()){ready(u);ready(v);}}
    for(int x:pos)if(x!=n-1)return std::nullopt;
    return days;
}
} // namespace eez::daily
