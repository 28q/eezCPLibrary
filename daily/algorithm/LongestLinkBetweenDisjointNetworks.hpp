#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct LongestNetworkLink{int length,left,right;};
inline LongestNetworkLink longest_link_between_disjoint_networks(int n,const std::vector<std::pair<int,int>>& edges,int s,int t){
    using namespace transport_detail;check(n>0 && s>=0 && s<n && t>=0 && t<n && s!=t);std::vector<std::vector<int>> g(n);
    for(auto[a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}
    std::vector<int> depth(n,-1);auto far=[&](int start){std::vector<int> q{start};depth[start]=0;for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(depth[u]<0){depth[u]=depth[q[i]]+1;q.push_back(u);}return q.back();};
    int x=far(s);check(depth[t]<0);int y=far(t);check(std::find(depth.begin(),depth.end(),-1)==depth.end());return {depth[x]+depth[y]+1,x,y};
}
} // namespace eez::daily
