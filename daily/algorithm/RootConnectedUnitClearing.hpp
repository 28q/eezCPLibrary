#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootConnectedUnitClearing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootConnectedUnitClearing.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct RootClearingBudget{std::uint64_t increments,decrements;std::uint64_t moves()const{return increments+decrements;}};
inline RootClearingBudget root_connected_unit_clearing(const std::vector<int>& p,const std::vector<std::int32_t>& values){
    using namespace transport_detail;Tree t(p);check(p.size()==values.size());std::vector<std::int64_t> plus(t.n),minus(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v]){
        plus[v]=std::max(plus[v],plus[u]);minus[v]=std::max(minus[v],minus[u]);}
        auto remain=std::int64_t(values[v])+(plus[v]-minus[v]);if(remain<0)plus[v]-=remain;else minus[v]+=remain;
    }
    return {U(plus[t.root]),U(minus[t.root])};
}
} // namespace eez::daily
