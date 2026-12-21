#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/NegativeCycle.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/NegativeCycle.hpp.html
#include "BellmanFord.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct NegativeCycleWitness {
    std::vector<int> vertices; // Closed: vertices.front() == vertices.back().
    std::vector<std::size_t> edges;
};

// All vertices are initially reachable from a virtual source at cost zero.
inline std::optional<NegativeCycleWitness> find_negative_cycle(
    int n,std::span<const BellmanFordEdge> edges) {
    using Size=std::size_t;
    if (n<0) throw std::invalid_argument("negative graph size");
    for (auto [u,v,w]:edges) {
        (void)w;
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("negative cycle vertex");
    }
    if (!n) return std::nullopt;
    std::vector<long long> dist(n,0);
    std::vector<Size> prev(n,edges.size());
    int last=-1;
    for (int round=0;round<n;++round) {
        last=-1;
        for (Size i=0;i<edges.size();++i) {
            const auto [u,v,w]=edges[i];
            if (w>0 && dist[u]>std::numeric_limits<long long>::max()-w) continue;
            if (w<0 && dist[u]<std::numeric_limits<long long>::min()-w)
                throw std::overflow_error("negative cycle relaxation overflow");
            const auto x=dist[u]+w;
            if (x<dist[v]) { dist[v]=x; prev[v]=i; last=v; }
        }
        if (last==-1) return std::nullopt;
    }
    for (int i=0;i<n;++i) last=edges[prev[last]].from;
    const int start=last;
    NegativeCycleWitness out{{start},{}};
    do {
        const auto e=prev[last];
        last=edges[e].from;
        out.edges.push_back(e); out.vertices.push_back(last);
    } while (last!=start);
    std::reverse(out.edges.begin(),out.edges.end());
    std::reverse(out.vertices.begin(),out.vertices.end());
    return out;
}
}  // namespace eez::daily
