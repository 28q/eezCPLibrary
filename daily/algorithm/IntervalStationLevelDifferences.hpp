#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalStationLevelDifferences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStationLevelDifferences.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <utility>

namespace eez::daily {
struct StationDifferencePlan { std::uint64_t score;std::vector<std::int32_t> level; };
inline StationDifferencePlan interval_station_level_differences(const std::vector<int>& p,const std::vector<std::pair<std::int32_t,std::int32_t>>& bounds){
    using namespace transport_detail;
    Tree t(p);check(p.size()==bounds.size());
    for(auto [a,b]:bounds)check(a<=b);
    auto level=[&](int v,int x){return x?bounds[v].second:bounds[v].first;};
    auto diff=[](std::int32_t x,std::int32_t y)->U{std::int64_t z=std::int64_t(x)-y;return U(z>=0?z:-z);};
    std::vector<std::array<U,2>> dp(t.n);std::vector<std::array<int,2>> pick(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;
        for(int u:t.child[v])for(int i=0;i<2;++i){U a=dp[u][0]+diff(level(v,i),level(u,0)),b=dp[u][1]+diff(level(v,i),level(u,1));
            pick[u][i]=b>a;dp[v][i]+=std::max(a,b);}
    }
    std::vector<int> side(t.n);side[t.root]=dp[t.root][1]>dp[t.root][0];
    StationDifferencePlan plan{dp[t.root][side[t.root]],std::vector<std::int32_t>(t.n)};
    for(int v:t.order){if(v!=t.root)side[v]=pick[v][side[p[v]]];plan.level[v]=level(v,side[v]);}
    return plan;
}
} // namespace eez::daily
