#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationTrackModeSwitches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StationTrackModeSwitches.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <utility>

namespace eez::daily {
struct SwitchRail{int u,v,mode;};
inline std::vector<int> track_mode_rides(int n,std::span<const SwitchRail>roads,std::span<const int> switches,int s,int mode){
    using namespace transport_detail;check(s>=0&&s<n&&n<=std::numeric_limits<int>::max()/2&&(mode==0||mode==1));
    std::vector<std::vector<std::pair<int,int>>>g(2*n);
    for(auto [a,b,m]:roads){check(a>=0&&a<n&&b>=0&&b<n&&(m==0||m==1));a+=m*n;b+=m*n;g[a].emplace_back(b,1);g[b].emplace_back(a,1);}
    for(int v:switches){check(v>=0&&v<n);g[v].emplace_back(v+n,0);g[v+n].emplace_back(v,0);}
    constexpr int inf=std::numeric_limits<int>::max();std::vector<int>d(2*n,inf);std::deque<std::pair<int,int>>q;q.emplace_back(s+mode*n,0);d[s+mode*n]=0;
    while(!q.empty()){auto [u,x]=q.front();q.pop_front();if(d[u]!=x)continue;
        for(auto [v,c]:g[u])if(x+c<d[v]){d[v]=x+c;if(c)q.emplace_back(v,x+c);else q.emplace_front(v,x);}}
    for(int v=0;v<n;++v){d[v]=std::min(d[v],d[n+v]);if(d[v]==inf)d[v]=-1;}d.resize(n);return d;
}
} // namespace eez::daily
