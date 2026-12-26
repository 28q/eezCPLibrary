#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleReversedArcRoundtrip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleReversedArcRoundtrip.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/StronglyConnectedComponents.hpp"
#include <utility>

namespace eez::daily {
inline int single_reverse_roundtrip(int n,std::span<const std::pair<int,int>>arcs,int s){
    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<int>> g(n);
    for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}auto sc=strongly_connected_components(g);
    int k=size(sc.groups.size()),home=sc.id[s];std::vector<int>p(k,-1),q(k,-1);p[home]=q[home]=size(sc.groups[home].size());
    for(int u=0;u<k;++u)if(p[u]>=0)for(int v:sc.dag[u])p[v]=std::max(p[v],p[u]+size(sc.groups[v].size()));
    for(int u=k-1;u>=0;--u)for(int v:sc.dag[u])if(q[v]>=0)q[u]=std::max(q[u],q[v]+size(sc.groups[u].size()));
    int ans=p[home];for(int u=0;u<k;++u)for(int v:sc.dag[u])if(q[u]>=0&&p[v]>=0)ans=std::max(ans,q[u]-q[home]+p[v]);return ans;
}
} // namespace eez::daily
