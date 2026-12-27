#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<std::uint32_t> one_unrepaired_road_capital_plans(const std::vector<int>& p,std::uint32_t mod){
    using namespace transport_detail;Tree t(p);check(mod>0);std::vector<U> down(t.n,1%mod),up(t.n);for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v])down[v]=down[v]*(1+down[u])%mod;}
    std::vector<std::uint32_t> ans(t.n);for(int v:t.order){const auto& children=t.child[v];std::vector<U> prefix(children.size()+1);prefix[0]=(up[v]+1)%mod;
        for(std::size_t i=0;i<children.size();++i)prefix[i+1]=prefix[i]*(1+down[children[i]])%mod;
        ans[v]=static_cast<std::uint32_t>(prefix.back());U tail=1%mod;
        for(std::size_t i=children.size();i-->0;){int u=children[i];up[u]=prefix[i]*tail%mod;tail=tail*(1+down[u])%mod;}}
    return ans;
}
} // namespace eez::daily
