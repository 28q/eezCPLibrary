#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BoundedFlow.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BoundedFlow.hpp.html
#include "MaxFlow.hpp"
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct BoundedFlowEdge { int from,to; long long lower,upper; };

// Find an edge-flow witness with the given outflow minus inflow at each vertex.
inline std::optional<std::vector<long long>> bounded_circulation(
    int n,std::span<const BoundedFlowEdge> edges,std::span<const long long> net_out={}) {
    constexpr auto hi=std::numeric_limits<long long>::max(), lo=std::numeric_limits<long long>::min();
    if (n<0 || (!net_out.empty() && net_out.size()!=std::size_t(n)))
        throw std::invalid_argument("invalid circulation size or balance list");
    if (n>std::numeric_limits<int>::max()-2) throw std::length_error("circulation too large");
    auto sum=[](long long a,long long b) {
        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error("circulation balance overflow");
        return a+b;
    };
    std::vector<long long> d(n);
    if (!net_out.empty()) d.assign(net_out.begin(),net_out.end());
    MaxFlow g(n+2);
    for (auto [u,v,low,up]:edges) {
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("circulation vertex");
        if (low<0 || low>up) throw std::invalid_argument("invalid flow bounds");
        g.add_edge(u,v,up-low);
        if (u!=v) { d[u]=sum(d[u],-low); d[v]=sum(d[v],low); }
    }
    long long pos=0,neg=0;
    for (int u=0;u<n;++u) {
        if (d[u]>0) { pos=sum(pos,d[u]); g.add_edge(n,u,d[u]); }
        if (d[u]<0) {
            if (d[u]==lo) throw std::overflow_error("circulation balance overflow");
            neg=sum(neg,-d[u]); g.add_edge(u,n+1,-d[u]);
        }
    }
    if (pos!=neg || g.flow(n,n+1,pos)!=pos) return std::nullopt;
    std::vector<long long> flow;
    flow.reserve(edges.size());
    for (std::size_t i=0;i<edges.size();++i) flow.push_back(edges[i].lower+g.edge(i).flow);
    return flow;
}

inline std::optional<std::vector<long long>> bounded_flow(
    int n,std::span<const BoundedFlowEdge> edges,int s,int t,long long value) {
    if (n<0 || s<0 || s>=n || t<0 || t>=n || s==t || value<0)
        throw std::invalid_argument("invalid terminals or flow value");
    if (n>std::numeric_limits<int>::max()-2) throw std::length_error("circulation too large");
    std::vector<long long> d(n);
    d[s]=value; d[t]=-value;
    return bounded_circulation(n,edges,d);
}

} // namespace eez::daily
