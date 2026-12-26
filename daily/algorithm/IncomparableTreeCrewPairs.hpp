#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncomparableTreeCrewPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncomparableTreeCrewPairs.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline int incomparable_tree_crew_pairs(const std::vector<int>& p){
    using namespace transport_detail;
    Tree t(p);std::vector<int> sz(t.n,1),pairs(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,h=-1;
        for(int u:t.child[v]){sz[v]+=sz[u];if(h<0 || sz[u]>sz[h])h=u;}
        if(h>=0){int s=sz[v]-1;pairs[v]=std::min(s/2,s-sz[h]+pairs[h]);}
    }
    return pairs[t.root];
}
} // namespace eez::daily
