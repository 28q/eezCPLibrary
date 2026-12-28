#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct SignedNeighborhoodLighthouseBenefit {
    static std::int64_t maximum(const std::vector<int>& p,const std::vector<std::int32_t>& beauty) {
        using namespace transport_detail;Tree t(p);check(p.size()==beauty.size());using I=std::int64_t;
        constexpr I none=std::numeric_limits<I>::min();std::vector<std::array<std::array<I,2>,2>>dp(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int self=0;self<2;++self){I all_off=0,some=none;
            for(int u:t.child[v]){auto [off,on]=dp[u][self];I S=all_off+on;if(some!=none)S=std::max(S,some+std::max(on,off));some=S;all_off+=off;}
            for(int parent=0;parent<2;++parent){I val=all_off+((self||parent)?beauty[v]:0);if(some!=none)val=std::max(val,some+beauty[v]);dp[v][parent][self]=val;}}}
        return std::max(dp[t.root][0][0],dp[t.root][0][1]);
    }
};
} // namespace eez::daily
