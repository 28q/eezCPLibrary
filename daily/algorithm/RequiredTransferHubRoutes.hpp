#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequiredTransferHubRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredTransferHubRoutes.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>

namespace eez::daily {
struct HubFareArc{int from,to;std::uint32_t cost;};
class RequiredTransferHubRoutes{
    int n_;using I=std::optional<std::int64_t>;
    std::vector<std::vector<I>>from_,to_;
public:
    RequiredTransferHubRoutes(int n,std::span<const HubFareArc>arcs,std::span<const int>hubs):n_(n){using namespace transport_detail;check(n>=0);
        WeightedDigraph g(n),r(n);for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});r[v].push_back({u,w});}
        std::vector<int>h(hubs.begin(),hubs.end());for(int v:h)check(v>=0&&v<n);std::sort(h.begin(),h.end());h.erase(std::unique(h.begin(),h.end()),h.end());
        for(int v:h){from_.push_back(dijkstra(g,v).dist);to_.push_back(dijkstra(r,v).dist);}}
    std::optional<std::uint64_t> fare(int s,int t)const{using namespace transport_detail;check(s>=0&&s<n_&&t>=0&&t<n_);std::optional<U>best;
        for(std::size_t i=0;i<from_.size();++i)if(to_[i][s]&&from_[i][t]){U val=U(*to_[i][s])+U(*from_[i][t]);if(!best||val<*best)best=val;}
        return best;}
};
} // namespace eez::daily
