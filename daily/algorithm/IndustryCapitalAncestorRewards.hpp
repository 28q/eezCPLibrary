#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndustryCapitalAncestorRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndustryCapitalAncestorRewards.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
inline std::pair<std::int64_t,std::vector<int>> industry_capital_ancestor_rewards(const std::vector<int>& p,int k){
    using namespace transport_detail;Tree t(p);check(k>=0 && k<=t.n);std::vector<int> count(t.n,1),order(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)count[p[*it]]+=count[*it];
    auto gain=[&](int v){return t.depth[v]-(count[v]-1);};std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int a,int b){return gain(a)!=gain(b)?gain(a)>gain(b):a<b;});order.resize(k);std::int64_t score=0;for(int v:order)score+=gain(v);
    return {score,std::move(order)};
}
} // namespace eez::daily
