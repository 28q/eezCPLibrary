#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentTreeTripDiscounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentTreeTripDiscounts.hpp.html
#include "detail/TransportTree.hpp"
#include "../tree/OfflineLCA.hpp"
#include <array>
#include <utility>

namespace eez::daily {
struct TreeTripDiscountResult{std::uint64_t cost;std::vector<int>discounted;};
inline TreeTripDiscountResult independent_tree_trip_discounts(const std::vector<int>&parent,const std::vector<std::uint32_t>& fee,const std::vector<std::pair<int,int>>&trips){
    using namespace transport_detail;check(parent.size()==fee.size());Tree tree(parent);int q=size(trips.size());auto lca=offline_lca(parent,trips);
    std::vector<std::int64_t>count(tree.n);for(int i=0;i<q;++i){auto[a,b]=trips[i];int v=lca[i];++count[a];++count[b];--count[v];if(parent[v]>=0)--count[parent[v]];}
    std::vector<std::array<U,2>>cost(tree.n);for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int v=*it;if(parent[v]>=0)count[parent[v]]+=count[v];
        cost[v]={U(count[v])*fee[v],U(count[v])*(fee[v]/2)};for(int w:tree.child[v]){
            cost[v][0]=add(cost[v][0],std::min(cost[w][0],cost[w][1]));cost[v][1]=add(cost[v][1],cost[w][0]);}}
    TreeTripDiscountResult r{std::min(cost[tree.root][0],cost[tree.root][1]),{}};std::vector<bool>use(tree.n);
    for(int v:tree.order)use[v]=(parent[v]<0||!use[parent[v]])&&cost[v][1]<cost[v][0];
    for(int v=0;v<tree.n;++v)if(use[v])r.discounted.push_back(v);
    return r;
}
} // namespace eez::daily
