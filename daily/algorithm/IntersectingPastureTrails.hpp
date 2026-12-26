#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntersectingPastureTrails.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntersectingPastureTrails.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <numeric>
#include <tuple>
#include <set>

namespace eez::daily {
struct PastureWalker{std::int32_t x,y;char direction;};
struct TrailStops{std::vector<std::optional<std::int64_t>>time;std::vector<int> parent,affected;};
inline TrailStops intersecting_pasture_trails(std::span<const PastureWalker>w){
    using namespace transport_detail;using I=std::int64_t;int n=size(w.size());std::set<std::int32_t>xs,ys;
    for(auto p:w)check((p.direction=='E'||p.direction=='N')&&xs.insert(p.x).second&&ys.insert(p.y).second);
    using Ev=std::tuple<I,int,int,I>;std::vector<Ev> events;
    for(int i=0;i<n;++i)if(w[i].direction=='E')for(int j=0;j<n;++j)if(w[j].direction=='N'){
        I e=I(w[j].x)-w[i].x,b=I(w[i].y)-w[j].y;if(e<0||b<0||e==b)continue;
        if(e<b)events.emplace_back(b,j,i,e);else events.emplace_back(e,i,j,b);}
    std::sort(events.begin(),events.end());TrailStops ans{std::vector<std::optional<I>>(n),std::vector<int>(n,-1),std::vector<int>(n)};
    for(auto [late,who,first,early]:events)if(!ans.time[who]&&(!ans.time[first]||*ans.time[first]>early)){ans.time[who]=late;ans.parent[who]=first;}
    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int a,int b){return I(w[a].x)+w[a].y<I(w[b].x)+w[b].y;});
    for(int i:order)if(ans.parent[i]>=0)ans.affected[ans.parent[i]]+=1+ans.affected[i];
    return ans;
}
} // namespace eez::daily
