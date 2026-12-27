#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootCreditByDescendantLevies.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootCreditByDescendantLevies.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t root_credit_by_descendant_levies(const std::vector<int>& p,const std::vector<std::uint32_t>& balance){
    using namespace transport_detail;Tree t(p);check(p.size()==balance.size());std::vector<U> cap(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){cap[v]=balance[v];continue;}
        U child=std::numeric_limits<U>::max();for(int u:t.child[v])child=std::min(child,cap[u]);
        if(v==t.root)cap[v]=U(balance[v])+child;
        else cap[v]=balance[v]>=child?child:(child+balance[v])/2;}
    return cap[t.root];
}
} // namespace eez::daily
