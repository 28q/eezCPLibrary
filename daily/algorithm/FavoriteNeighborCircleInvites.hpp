#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FavoriteNeighborCircleInvites.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteNeighborCircleInvites.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<int> favorite_neighbor_circle_invites(const std::vector<int>& f){
    using namespace transport_detail;int n=size(f.size());std::vector<int> deg(n),prev(n,-1),depth(n,1),q;
    for(int i=0;i<n;++i){check(f[i]>=0 && f[i]<n && f[i]!=i);++deg[f[i]];}
    for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);
    for(std::size_t j=0;j<q.size();++j){int u=q[j],v=f[u];if(depth[v]<depth[u]+1){depth[v]=depth[u]+1;prev[v]=u;}if(--deg[v]==0)q.push_back(v);}
    std::vector<int> pairs,large;
    for(int r=0;r<n;++r)if(deg[r]){std::vector<int> cycle;int v=r;
        do{cycle.push_back(v);deg[v]=0;v=f[v];}while(v!=r);
        if(cycle.size()==2){std::vector<int> left;for(int u=cycle[0];u>=0;u=prev[u])left.push_back(u);
            pairs.insert(pairs.end(),left.rbegin(),left.rend());for(int u=cycle[1];u>=0;u=prev[u])pairs.push_back(u);
        }else if(cycle.size()>large.size())large=std::move(cycle);
    }
    return pairs.size()>large.size()?pairs:large;
}
} // namespace eez::daily
