#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalDelayRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalDelayRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <cmath>
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct ReciprocalDelayArc { int from,to; std::int32_t base,delay; };
inline std::vector<std::int64_t> reciprocal_delay_arrival(int n,std::span<const ReciprocalDelayArc> arcs,int s,std::uint32_t start=0) {
    using I=std::int64_t;
    transport_detail::check(n>0 && 0<=s && s<n);
    struct Edge {int to; I c,d,k;};
    std::vector<std::vector<Edge>> adj(n);
    for(auto [a,b,c,d]:arcs) {
        transport_detail::check(0<=a && a<n && 0<=b && b<n && c>=0 && d>=0);
        I k=static_cast<I>(std::sqrt(static_cast<double>(d)));
        while((k+1)*(k+1)<=d) ++k;
        while(k*k>d) --k;
        adj[a].push_back({b,c,d,k});
    }
    using Item=std::pair<I,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<>> q;
    std::vector<I> dist(n,-1);
    dist[s]=start; q.push({start,s});
    while(!q.empty()) {
        auto [t,v]=q.top(); q.pop(); if(t!=dist[v]) continue;
        for(auto [u,c,d,k]:adj[v]) {
            I best=t+c+d/(t+1);
            for(I x:{k,k+1}) if(x>t) best=std::min(best,x-1+c+d/x);
            if(dist[u]<0 || best<dist[u]) {dist[u]=best;q.push({best,u});}
        }
    }
    return dist;
}
} // namespace eez::daily
