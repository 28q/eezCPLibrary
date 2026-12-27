#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EquidistantDepotCandidateCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EquidistantDepotCandidateCounts.hpp.html
#include "detail/TransportRootIndex.hpp"

namespace eez::daily {
class EquidistantDepotCandidateCounts {
    transport_detail::RootIndex t_;std::vector<int> sub_;
    int branch(int c,int a)const{return t_.po.contains(c,a)?sub_[t_.jump(a,t_.tree.depth[a]-t_.tree.depth[c]-1)]:t_.tree.n-sub_[c];}
public:
    explicit EquidistantDepotCandidateCounts(std::span<const int> p):t_(p),sub_(p.size(),1){
        for(auto it=t_.tree.order.rbegin();it!=t_.tree.order.rend();++it)if(p[*it]>=0)sub_[p[*it]]+=sub_[*it];}
    int count(int a,int b)const{auto& t=t_.tree;transport_detail::check(0<=a&&a<t.n&&0<=b&&b<t.n);if(a==b)return t.n;
        int d=t_.distance(a,b);if(d%2)return 0;if(t.depth[a]<t.depth[b])std::swap(a,b);int c=t_.jump(a,d/2);
        return t.n-branch(c,a)-branch(c,b);}
};
} // namespace eez::daily
