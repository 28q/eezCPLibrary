#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedTreeItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedTreeItinerary.hpp.html
#include "../tree/HeavyLightDecomposition.hpp"
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint32_t signed_tree_itinerary(const HeavyLightDecomposition& tree,std::span<const int> stops,
                 std::int64_t target,std::uint32_t mod,std::size_t max_target){
    using namespace transport_detail;size(stops.size());check(mod!=0);
    int n=tree.size();std::vector<std::int64_t> count(n);
    for(int v:stops)check(v>=0&&v<n);
    for(std::size_t i=1;i<stops.size();++i){int a=stops[i-1],b=stops[i],p=tree.lca(a,b);
        ++count[a];++count[b];count[p]-=2;}
    U total=0;
    for(int j=n;j-->1;){int v=tree.vertex_at(j);total+=static_cast<U>(count[v]);count[tree.parent(v)]+=count[v];}
    U k=target>=0?U(target):U(-(target+1))+1;
    if(k>total||(total-k)%2)return 0;
    U half=(total-k)/2;
    if(half>max_target||half>=std::vector<std::uint32_t>().max_size())throw std::length_error("tree route target");
    auto h=static_cast<std::size_t>(half);
    std::vector<std::uint32_t> d(h+1);d[0]=1%mod;
    for(int j=1;j<n;++j){
        U w=static_cast<U>(count[tree.vertex_at(j)]);if(w>h)continue;
        for(std::size_t v=h+1;v-->static_cast<std::size_t>(w);)
            d[v]=(U(d[v])+d[v-static_cast<std::size_t>(w)])%mod;
    }return d[h];
}
} // namespace eez::daily
