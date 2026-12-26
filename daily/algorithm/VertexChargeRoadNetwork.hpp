#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VertexChargeRoadNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/VertexChargeRoadNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <tuple>

namespace eez::daily {
struct CityRoadOffer{int a,b;std::uint32_t price;};
struct ChosenCityRoad{int a,b,offer;};
struct VertexChargeNetworkPlan{std::uint64_t cost;std::vector<ChosenCityRoad>edges;};
inline VertexChargeNetworkPlan vertex_charge_road_network(const std::vector<std::uint32_t>&fee,const std::vector<CityRoadOffer>&offers){
    using namespace transport_detail;int n=size(fee.size()),m=size(offers.size());std::vector<std::tuple<U,int,int,int>>pool;
    for(int i=0;i<m;++i){auto e=offers[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);pool.emplace_back(e.price,e.a,e.b,i);}
    VertexChargeNetworkPlan r{0,{}};if(!n)return r;int hub=static_cast<int>(std::min_element(fee.begin(),fee.end())-fee.begin());
    for(int i=0;i<n;++i)if(i!=hub)pool.emplace_back(U(fee[hub])+fee[i],hub,i,-1);
    std::sort(pool.begin(),pool.end());UnionFind uf(n);for(auto[c,a,b,id]:pool)if(uf.merge(a,b)){r.cost+=c;r.edges.push_back({a,b,id});}
    return r;
}
} // namespace eez::daily
