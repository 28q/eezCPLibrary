#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DagTotalBenefitPriceRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DagTotalBenefitPriceRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct DagTotalBenefitPriceRoute {
    struct Edge{int from,to;std::uint32_t benefit,price;};
    static std::optional<long double> maximum(int n,std::span<const Edge> edges,int s,int t,int rounds=80){
        using transport_detail::check;check(0<=s&&s<t&&t<n&&rounds>0);std::vector<std::vector<Edge>>g(n);long double lo=0,hi=0;
        for(auto e:edges){check(0<=e.from&&e.from<e.to&&e.to<n&&e.price>0);g[e.from].push_back(e);hi=std::max(hi,static_cast<long double>(e.benefit)/e.price);}
        auto test=[&](long double x){std::vector<long double>dp(n,-std::numeric_limits<long double>::infinity());dp[s]=0;
            for(int i=s;i<t;++i)for(auto e:g[i])dp[e.to]=std::max(dp[e.to],dp[i]+e.benefit-x*e.price);
            return dp[t]>=0;};
        if(!test(0))return {};
        for(int i=0;i<rounds;++i){auto m=(lo+hi)/2;if(m==lo||m==hi)break;if(test(m))lo=m;else hi=m;}
        return lo;
    }
};
} // namespace eez::daily
