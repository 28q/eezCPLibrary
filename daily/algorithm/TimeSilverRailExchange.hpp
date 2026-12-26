#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimeSilverRailExchange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TimeSilverRailExchange.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <tuple>
#include <functional>
#include <queue>

namespace eez::daily {
struct SilverRail{int u,v;std::uint32_t coins,time;};struct SilverBooth{std::uint32_t coins,time;};
inline std::vector<std::optional<std::uint64_t>> silver_rail_times(int n,std::span<const SilverRail> roads,
        std::span<const SilverBooth> exchange,int s,std::uint64_t initial,std::size_t state_limit=5000000){
    using namespace transport_detail;check(n>0&&s>=0&&s<n&&exchange.size()==std::size_t(n));
    std::uint32_t fee=0;using Arc=std::tuple<int,std::uint32_t,std::uint32_t>;std::vector<std::vector<Arc>>g(n);
    for(auto [u,v,a,b]:roads){check(u>=0&&u<n&&v>=0&&v<n);fee=std::max(fee,a);g[u].emplace_back(v,a,b);g[v].emplace_back(u,a,b);}
    U cap=U(n-1)*fee;if(cap+1>state_limit/std::size_t(n))throw std::length_error("silver rail state cap");
    std::size_t width=std::size_t(cap)+1;std::vector<std::optional<U>> d(width*n),ans(n);
    using P=std::tuple<U,int,U>;std::priority_queue<P,std::vector<P>,std::greater<P>> q;
    auto relax=[&](U x,int v,U coin){auto& val=d[std::size_t(v)*width+std::size_t(coin)];if(!val||x<*val){val=x;q.emplace(x,v,coin);}};
    relax(0,s,std::min(cap,initial));while(!q.empty()){auto [x,u,coin]=q.top();q.pop();if(d[std::size_t(u)*width+std::size_t(coin)]!=x)continue;
        if(!ans[u])ans[u]=x;
        auto [a,b]=exchange[u];relax(add(x,b),u,std::min(cap,coin+a));
        for(auto [v,cost,time]:g[u])if(cost<=coin)relax(add(x,time),v,coin-cost);
    }return ans;
}
} // namespace eez::daily
