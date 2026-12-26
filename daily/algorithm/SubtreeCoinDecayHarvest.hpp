#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeCoinDecayHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeCoinDecayHarvest.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <utility>

namespace eez::daily {
struct DecayHarvestPlan{std::int64_t points;std::vector<int> halve;};
inline DecayHarvestPlan subtree_coin_decay_harvest(const std::vector<int>& p,const std::vector<std::uint32_t>& coins,std::uint32_t fee){
    using namespace transport_detail;Tree t(p);check(p.size()==coins.size());
    std::vector<std::array<std::int64_t,33>> dp(t.n);
    auto options=[&](int v,int s){auto value=coins[v]>>s;std::int64_t paid=std::int64_t(value)-fee,half=value/2;
        for(int u:t.child[v]){paid+=dp[u][s];half+=dp[u][s+1];}return std::pair{paid,half};};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it)for(int s=0;s<32;++s){auto [paid,half]=options(*it,s);dp[*it][s]=std::max(paid,half);}
    DecayHarvestPlan plan{dp[t.root][0],{}};std::vector<int> shift(t.n);
    for(int v:t.order){int s=shift[v];bool halve=true;if(s<32){auto [a,b]=options(v,s);halve=b>a;}
        if(halve)plan.halve.push_back(v);
        for(int u:t.child[v])shift[u]=std::min(32,s+int(halve));}
    return plan;
}
} // namespace eez::daily
