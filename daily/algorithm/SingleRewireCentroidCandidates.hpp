#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRewireCentroidCandidates.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRewireCentroidCandidates.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<int> single_rewire_centroid_candidates(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);int h=t.n/2;std::vector<int> sz(t.n,1),down(t.n),up(t.n),can(t.n,1);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;
        for(int u:t.child[v]){sz[v]+=sz[u];down[v]=std::max(down[v],down[u]);}
        if(sz[v]<=h)down[v]=sz[v];
    }
    for(int v:t.order){
        if(t.n-sz[v]>h && t.n-sz[v]-up[v]>h)can[v]=0;
        int first=0,second=0,which=-1;
        for(int u:t.child[v]){if(sz[u]>h && sz[u]-down[u]>h)can[v]=0;
            if(down[u]>first){second=first;first=down[u];which=u;}else second=std::max(second,down[u]);}
        for(int u:t.child[v])up[u]=t.n-sz[u]<=h?t.n-sz[u]:std::max(up[v],which==u?second:first);
    }
    return can;
}
} // namespace eez::daily
