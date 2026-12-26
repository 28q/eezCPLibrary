#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementaryRoadRailPair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryRoadRailPair.hpp.html
#include "detail/TransportTree.hpp"
#include <list>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct RoadRailJourney{int hours;std::vector<int>rail,road;};
inline std::optional<RoadRailJourney> complementary_road_rail_pair(int n,const std::vector<std::pair<int,int>>&rail,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>g(n);bool direct=false;
    for(auto[a,b]:rail){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);direct|=(a==s&&b==t)||(b==s&&a==t);}
    if(s==t)return RoadRailJourney{0,{s},{s}};
    std::queue<int>q;std::vector<int>prev(n,-1),tag(n,-1);prev[s]=s;q.push(s);std::list<int>remaining;
    if(direct)for(int i=0;i<n;++i)if(i!=s)remaining.push_back(i);
    while(!q.empty()&&prev[t]<0){int u=q.front();q.pop();if(!direct){for(int v:g[u])if(prev[v]<0){prev[v]=u;q.push(v);}}
        else{for(int v:g[u])tag[v]=u;
            for(auto i=remaining.begin();i!=remaining.end();){int v=*i;if(tag[v]==u){++i;continue;}i=remaining.erase(i);prev[v]=u;q.push(v);}}}
    if(prev[t]<0)return std::nullopt;
    std::vector<int>p{t};while(p.back()!=s)p.push_back(prev[p.back()]);std::reverse(p.begin(),p.end());int h=size(p.size())-1;
    if(direct)return RoadRailJourney{h,{s,t},std::move(p)};
    return RoadRailJourney{h,std::move(p),{s,t}};
}
} // namespace eez::daily
