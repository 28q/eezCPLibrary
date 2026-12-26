#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint32_t adversarial_prize_erasure_tree_descent(const std::vector<int>& p,const std::vector<std::uint32_t>& prize){
    using namespace transport_detail;Tree t(p);check(t.n>=2 && p.size()==prize.size() && prize[t.root]==0);auto values=prize;
    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());
    auto can=[&](std::uint32_t goal){std::vector<int> need(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,s=0;for(int u:t.child[v])s+=need[u];need[v]=std::max(0,s-1)+(v!=t.root && prize[v]>=goal);}
        return need[t.root]>0;};
    int lo=0,hi=size(values.size())-1;while(lo<hi){int d=hi-lo,mid=lo+d/2+d%2;if(can(values[mid]))lo=mid;else hi=mid-1;}
    return values[lo];
}
} // namespace eez::daily
