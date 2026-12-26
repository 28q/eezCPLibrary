#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityFeeRouteRatio.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityFeeRouteRatio.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include "../math/RationalCompare.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct FreightPipe{int u,v;std::uint32_t fee,capacity;};
inline std::optional<std::pair<std::uint32_t,std::int64_t>> capacity_fee_ratio(int n,std::span<const FreightPipe>pipes,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&s!=t);std::vector<std::uint32_t>caps;for(auto [u,v,w,c]:pipes){
        check(u>=0&&u<n&&v>=0&&v<n&&w>0&&c>0);caps.push_back(c);}
    std::sort(caps.begin(),caps.end());caps.erase(std::unique(caps.begin(),caps.end()),caps.end());
    std::optional<std::pair<std::uint32_t,std::int64_t>>best;for(auto cap:caps){WeightedDigraph g(n);for(auto [u,v,w,c]:pipes)if(c>=cap){g[u].push_back({v,w});g[v].push_back({u,w});}
        auto val=dijkstra(g,s).dist[t];if(val&&(!best||rational_compare(cap,*val,best->first,best->second)>0))best=std::pair{cap,*val};}
    return best;
}
} // namespace eez::daily
