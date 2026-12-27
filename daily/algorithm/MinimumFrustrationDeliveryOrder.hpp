#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFrustrationDeliveryOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrustrationDeliveryOrder.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t,std::vector<int>> minimum_frustration_delivery_order(const std::vector<int>& wanted,const std::vector<std::uint32_t>& cost){
    using namespace transport_detail;int n=size(wanted.size());check(wanted.size()==cost.size());std::vector<int> degree(n),order;for(int u:wanted){check(u>=0 && u<n);++degree[u];}
    for(int v=0;v<n;++v)if(!degree[v])order.push_back(v);
    for(std::size_t i=0;i<order.size();++i)if(--degree[wanted[order[i]]]==0)order.push_back(wanted[order[i]]);
    U ans=0;for(int s=0;s<n;++s)if(degree[s]){int cheap=s,v=s;do{degree[v]=0;if(cost[v]<cost[cheap])cheap=v;v=wanted[v];}while(v!=s);
        if(wanted[cheap]!=cheap)ans+=cost[cheap];
        v=wanted[cheap];do{order.push_back(v);v=wanted[v];}while(v!=wanted[cheap]);}
    return {ans,std::move(order)};
}
} // namespace eez::daily
