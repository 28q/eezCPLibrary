#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafDeparturesUntilTarget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafDeparturesUntilTarget.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct LeafDeparturesUntilTarget {
    static std::vector<int> counts(std::span<const int> p){
        transport_detail::Tree t(p);std::vector<int> sub(t.n,1),largest(t.n),ans(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it;if(p[u]>=0){sub[p[u]]+=sub[u];largest[p[u]]=std::max(largest[p[u]],sub[u]);}}
        for(int i=0;i<t.n;++i)ans[i]=t.n-std::max(largest[i],t.n-sub[i]);
        return ans;
    }
};
} // namespace eez::daily
