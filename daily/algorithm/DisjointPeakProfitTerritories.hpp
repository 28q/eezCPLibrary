#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPeakProfitTerritories.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPeakProfitTerritories.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct PeakProfitTerritories {std::int64_t average;int count;std::int64_t total;};
inline PeakProfitTerritories disjoint_peak_profit_territories(const std::vector<int>& p,const std::vector<std::int32_t>& w){
    using namespace transport_detail;
    Tree t(p);check(p.size()==w.size());
    std::vector<std::int64_t> dp(t.n);
    std::int64_t best=std::numeric_limits<std::int64_t>::min();int count=0;
    for(int pass=0;pass<2;++pass)for(auto it=t.order.rbegin();it!=t.order.rend();++it){
        int v=*it;std::int64_t x=w[v];for(int u:t.child[v])if(dp[u]>0)x+=dp[u];
        if(pass==0)best=std::max(best,x);
        if(pass==1 && x==best){++count;x=0;}
        dp[v]=x;
    }
    return {best,count,best*count};
}
} // namespace eez::daily
