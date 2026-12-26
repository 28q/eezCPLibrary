#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfPriceFlightTicket.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HalfPriceFlightTicket.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct DiscountFlight{int from,to;std::uint32_t price;};
inline std::optional<std::pair<std::uint64_t,int>> half_price_flight(int n,std::span<const DiscountFlight>flights,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int m=size(flights.size());WeightedDigraph g(n),r(n);
    for(auto [u,v,w]:flights){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});r[v].push_back({u,w});}
    auto d=dijkstra(g,s).dist,b=dijkstra(r,t).dist;std::optional<std::pair<U,int>>best;for(int i=0;i<m;++i){
        auto [u,v,w]=flights[i];if(d[u]&&b[v]){std::pair<U,int>candidate{U(*d[u])+w/2+U(*b[v]),i};if(!best||candidate<*best)best=candidate;}}
    return best;
}
} // namespace eez::daily
