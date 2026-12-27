#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <algorithm>
#include <array>
#include <numeric>
#include <optional>

namespace eez::daily {
struct CliqueRoadOffer{std::vector<int> members;std::uint32_t price;};
struct CliqueRoadPurchases{std::uint64_t cost=0;std::vector<std::array<int,3>> edges;};
inline std::optional<CliqueRoadPurchases> priced_clique_road_group_purchases(int n,const std::vector<CliqueRoadOffer>& offers){
    using namespace transport_detail;check(n>0);int groups=size(offers.size());std::vector<int> order(groups);
    for(const auto& o:offers)for(int v:o.members)check(v>=0 && v<n);
    std::iota(order.begin(),order.end(),0);std::stable_sort(order.begin(),order.end(),[&](int a,int b){return offers[a].price<offers[b].price;});
    UnionFind uf(n);CliqueRoadPurchases ans;
    for(int i:order){const auto& o=offers[i];if(o.members.empty())continue;
        int a=o.members.front();for(int b:o.members)if(uf.leader(a)!=uf.leader(b)){
            uf.merge(a,b);ans.edges.push_back({a,b,i});ans.cost+=o.price;}}
    if(ans.edges.size()!=static_cast<std::size_t>(n-1))return std::nullopt;
    return ans;
}
} // namespace eez::daily
