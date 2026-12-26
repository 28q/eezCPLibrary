#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DegradingTireRace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DegradingTireRace.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::int64_t degrading_tire_race(std::span<const std::pair<int,int>> tires,int change,int laps) {
    using I=std::int64_t;
    transport_detail::check(change>=0&&laps>=0&&!tires.empty());
    int fresh=std::numeric_limits<int>::max();
    for(auto [f,r]:tires){transport_detail::check(f>0&&r>=2);fresh=std::min(fresh,f);}
    const I limit=I(change)+fresh, inf=std::numeric_limits<I>::max();
    std::vector<I> stint(1,0);
    for(auto [f,r]:tires){
        I lap=f,total=0;
        for(int len=1;len<=laps&&lap<=limit;++len){
            total+=lap;
            if(static_cast<int>(stint.size())==len) stint.push_back(total);
            else stint[len]=std::min(stint[len],total);
            if(lap>limit/r)break;
            lap*=r;
        }
    }
    std::vector<I> dp(static_cast<std::size_t>(laps)+1,inf);dp[0]=0;
    for(std::size_t n=1;n<dp.size();++n)for(std::size_t j=1;j<stint.size()&&j<=n;++j) {
        const I y=stint[j]+(n==j?0:change);
        if(y<=inf-dp[n-j])dp[n]=std::min(dp[n],dp[n-j]+y);
    }
    return dp.back();
}
} // namespace eez::daily
