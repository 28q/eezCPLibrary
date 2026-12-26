#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RouteOrderedTrade.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RouteOrderedTrade.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <tuple>
#include <utility>

namespace eez::daily {
inline std::optional<std::tuple<std::int64_t,int,int>> route_ordered_trade(std::span<const std::int32_t> prices,std::span<const std::pair<int,int>> roads){
    using namespace transport_detail;int n=size(prices.size());std::vector<std::vector<int>>g(n);for(auto [u,v]:roads){check(u>=0&&u<v&&v<n);g[u].push_back(v);}
    std::vector<int>buy(n,-1);using A=std::tuple<std::int64_t,int,int>;std::optional<A>ans;
    auto better=[&](int u,int v){return v<0||std::pair{prices[u],u}<std::pair{prices[v],v};};
    for(int u=0;u<n;++u){int b=buy[u];if(b>=0){A cur{std::int64_t(prices[u])-prices[b],-b,-u};if(!ans||cur>*ans)ans=cur;}
        if(better(u,b))b=u;
        for(int v:g[u])if(better(b,buy[v]))buy[v]=b;}
    if(ans){std::get<1>(*ans)=-std::get<1>(*ans);std::get<2>(*ans)=-std::get<2>(*ans);}return ans;
}
} // namespace eez::daily
