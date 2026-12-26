#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumLeafRemovalMileage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLeafRemovalMileage.hpp.html
#include "detail/TransportTreeHops.hpp"
#include <utility>

namespace eez::daily {
struct LeafMileagePlan{std::uint64_t mileage;std::vector<std::pair<int,int>> moves;};
inline LeafMileagePlan maximum_leaf_removal_mileage(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back();
    auto da=tree_hops(t,p,a);int b=da.order.back();auto db=tree_hops(t,p,b);int d=da.distance[b];
    LeafMileagePlan plan{0,{}};
    for(auto it=da.order.rbegin();it!=da.order.rend();++it){int v=*it;
        if(da.distance[v]!=d-db.distance[v]){bool to_a=da.distance[v]>=db.distance[v];plan.moves.emplace_back(v,to_a?a:b);plan.mileage+=to_a?da.distance[v]:db.distance[v];}
    }
    for(int v:da.order)if(v!=b && da.distance[v]==d-db.distance[v]){plan.moves.emplace_back(v,b);plan.mileage+=db.distance[v];}
    return plan;
}
} // namespace eez::daily
