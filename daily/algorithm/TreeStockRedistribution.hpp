#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeStockRedistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeStockRedistribution.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct StockTreeMove{int from,to;std::uint64_t quantity;};
inline std::optional<std::vector<StockTreeMove>> tree_stock_redistribution(const std::vector<int>&parent,
    const std::vector<std::uint32_t>&initial,const std::vector<std::uint32_t>&goal){
    using namespace transport_detail;check(initial.size()==parent.size()&&goal.size()==parent.size());
    if(parent.empty())return std::vector<StockTreeMove>{};
    Tree tr(parent);std::vector<std::int64_t>excess(tr.n);std::vector<StockTreeMove>up,down;
    for(int v=0;v<tr.n;++v)excess[v]=std::int64_t(initial[v])-goal[v];
    for(auto it=tr.order.rbegin();it!=tr.order.rend();++it){int v=*it,p=parent[v];if(p<0)continue;
        excess[p]+=excess[v];if(excess[v]>0)up.push_back({v,p,U(excess[v])});if(excess[v]<0)down.push_back({p,v,U(-excess[v])});}
    if(excess[tr.root])return std::nullopt;
    up.insert(up.end(),down.rbegin(),down.rend());return up;
}
} // namespace eez::daily
