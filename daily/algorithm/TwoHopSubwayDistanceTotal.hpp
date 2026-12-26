#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHopSubwayDistanceTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopSubwayDistanceTotal.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t two_hop_subway_distance_total(const std::vector<int>& p){
    using namespace transport_detail;
    Tree t(p);std::vector<U> sz(t.n,1);U ans=0,odd_vertices=0,carry=0;
    auto half_add=[&](U x){ans=add(ans,x/2);carry+=x%2;if(carry==2){ans=add(ans,1);carry=0;}};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){
        int v=*it;odd_vertices+=t.depth[v]%2;
        if(v!=t.root){half_add(sz[v]*(t.n-sz[v]));sz[p[v]]+=sz[v];}
    }
    half_add(odd_vertices*(t.n-odd_vertices));return ans;
}
} // namespace eez::daily
