#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenRoadJourneyCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenRoadJourneyCounts.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct ForbiddenRoadJourneyCounts {
    using Edge=std::pair<int,int>;
    static std::vector<int> solve(int n,std::span<const Edge> forbidden,int source,int k,int mod=998244353){
        using transport_detail::check;check(n>0&&0<=source&&source<n&&k>=0&&mod>0);std::vector<Edge> e;
        for(auto[a,b]:forbidden){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);if(a>b)std::swap(a,b);e.emplace_back(a,b);}
        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());
        std::vector<int> dp(n),t(n);dp[source]=1%mod;
        auto sub=[&](int a,int b){return a>=b?a-b:mod-(b-a);};
        for(int j=0;j<k;++j){std::int64_t sum=0;for(int v:dp)sum+=v;int x=int(sum%mod);
            for(int i=0;i<n;++i)t[i]=sub(x,dp[i]);
            for(auto[a,b]:e){t[a]=sub(t[a],dp[b]);t[b]=sub(t[b],dp[a]);}dp.swap(t);
        }
        return dp;
    }
};
} // namespace eez::daily
