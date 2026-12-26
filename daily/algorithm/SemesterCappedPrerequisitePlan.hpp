#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SemesterCappedPrerequisitePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SemesterCappedPrerequisitePlan.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<std::vector<int>>> semester_capped_prerequisite_plan(int n,const std::vector<std::pair<int,int>>& before,int k){
    using namespace transport_detail;check(n>=0 && k>0);if(n>18)throw std::length_error("semester state limit");
    std::vector<unsigned> prereq(n);for(auto[a,b]:before){check(a>=0 && a<n && b>=0 && b<n);prereq[b]|=1u<<a;}
    unsigned all=(1u<<n)-1;std::vector<int> dp(all+1,n+1);std::vector<unsigned> prev(all+1);dp[0]=0;
    for(unsigned mask=0;mask<all;++mask)if(dp[mask]<=n){
        unsigned options=0;for(int v=0;v<n;++v)if(!(mask>>v&1u) && !(prereq[v]&~mask))options|=1u<<v;
        if(!options)continue;
        auto take=[&](unsigned term){unsigned nx=mask|term;if(dp[nx]>dp[mask]+1){dp[nx]=dp[mask]+1;prev[nx]=mask;}};
        if(std::popcount(options)<=k)take(options);
        else for(unsigned sub=options;sub;sub=(sub-1)&options)if(std::popcount(sub)==k)take(sub);
    }
    if(dp[all]>n)return std::nullopt;
    std::vector<std::vector<int>> plan;
    for(unsigned mask=all;mask;mask=prev[mask]){plan.emplace_back();unsigned term=mask^prev[mask];while(term){plan.back().push_back(std::countr_zero(term));term&=term-1;}}
    std::reverse(plan.begin(),plan.end());return plan;
}
} // namespace eez::daily
