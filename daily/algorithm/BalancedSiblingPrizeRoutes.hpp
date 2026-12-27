#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedSiblingPrizeRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedSiblingPrizeRoutes.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>

namespace eez::daily {
inline std::uint64_t balanced_sibling_prize_routes(const std::vector<int>& p,const std::vector<std::uint32_t>& score,std::uint32_t k){
    using namespace transport_detail;Tree t(p);check(score.size()==p.size());std::vector<U> q(t.n),base(t.n),gain(t.n);q[t.root]=k;
    for(int v:t.order)if(!t.child[v].empty())for(int u:t.child[v])q[u]=q[v]/t.child[v].size();
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;U z=q[v]*score[v];std::vector<U> extra;
        for(int u:t.child[v]){z=add(z,base[u]);extra.push_back(gain[u]);}gain[v]=score[v];if(!extra.empty()){
            std::sort(extra.begin(),extra.end(),std::greater<U>{});auto r=static_cast<std::size_t>(q[v]%extra.size());
            for(std::size_t i=0;i<r;++i)z=add(z,extra[i]);
            gain[v]=add(gain[v],extra[r]);}base[v]=z;}
    return base[t.root];
}
} // namespace eez::daily
