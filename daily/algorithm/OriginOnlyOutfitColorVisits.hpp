#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OriginOnlyOutfitColorVisits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OriginOnlyOutfitColorVisits.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <array>

namespace eez::daily {
struct OriginOnlyOutfitColorVisits {
    struct Stop{std::uint32_t position;int color;};
    static std::uint64_t minimum(const std::vector<Stop>& stops,int k) {
        using namespace transport_detail;check(k>=0&&k<=size(stops.size()));std::map<int,std::vector<std::uint32_t>>group;
        for(auto [x,c]:stops)group[c].push_back(x);
        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::array<U,2>>dp(std::size_t(k)+1,{inf,inf});dp[0][0]=0;
        for(auto& [color,row]:group){(void)color;std::sort(row.begin(),row.end());auto next=dp;
            for(int i=0;i<k;++i)for(int j=1;j<=std::min(k-i,size(row.size()));++j){U x=row[j-1];
                for(int used=0;used<2;++used)if(dp[i][used]!=inf)next[i+j][used]=std::min(next[i+j][used],dp[i][used]+2*x);
                if(dp[i][0]!=inf)next[i+j][1]=std::min(next[i+j][1],dp[i][0]+x);}
            dp.swap(next);}
        return std::min(dp[k][0],dp[k][1]);
    }
};
} // namespace eez::daily
