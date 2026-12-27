#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitDagMeetingTime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitDagMeetingTime.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <array>

namespace eez::daily {
struct NoWaitDagMeetingTime {
    struct Road{int from,to,time_a,time_b;};
    static std::optional<int> earliest(int n,std::span<const Road> roads,int s,int t,int horizon){
        using transport_detail::check;check(0<=s&&s<=t&&t<n&&horizon>=0);std::size_t lim=std::size_t(horizon)+1;
        std::vector<std::vector<Road>>g(n);for(auto e:roads){check(0<=e.from&&e.from<e.to&&e.to<n&&e.time_a>=0&&e.time_b>=0);g[e.from].push_back(e);}
        std::vector<std::vector<std::array<bool,2>>>dp(n,std::vector<std::array<bool,2>>(lim));dp[s][0]={true,true};
        for(int u=s;u<t;++u)for(auto e:g[u])for(int i=0;i<2;++i){auto w=std::size_t(i?e.time_b:e.time_a);
            if(w<lim)for(std::size_t j=0;j<lim-w;++j)if(dp[u][j][i])dp[e.to][j+w][i]=true;}
        for(std::size_t j=0;j<lim;++j)if(dp[t][j][0]&&dp[t][j][1])return int(j);
        return {};
    }
};
} // namespace eez::daily
