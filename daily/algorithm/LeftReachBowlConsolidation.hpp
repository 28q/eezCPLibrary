#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftReachBowlConsolidation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftReachBowlConsolidation.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
inline std::optional<int> left_reach_bowl_consolidation(const std::vector<int>& reach,const std::vector<int>& occupied){
    using namespace transport_detail;check(reach.size()==occupied.size());bits(occupied);int n=size(reach.size()),prev=0,ans=0;
    for(int i=0;i<n;++i){check(reach[i]>=0&&reach[i]<=i);if(!i||!occupied[i])continue;
        int lo=i,hi=i;while(lo>prev){int next=lo;for(int v=lo;v<=hi;++v)next=std::min(next,v-reach[v]);
            if(next==lo)return std::nullopt;
            hi=lo-1;lo=std::max(next,prev);++ans;}prev=i;}
    return ans;
}
} // namespace eez::daily
