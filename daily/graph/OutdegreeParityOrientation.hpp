#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OutdegreeParityOrientation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/OutdegreeParityOrientation.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
enum class EdgeOrientation { Free, Forward, Backward };
struct ParityOrientationEdge { int u,v; EdgeOrientation fixed=EdgeOrientation::Free; };
struct OutdegreeParityOrientation {
    bool feasible;
    std::vector<bool> reversed;
    // An entire free-edge component with incompatible total parity.
    std::vector<int> obstruction;
};

inline OutdegreeParityOrientation orient_outdegree_parity(
    std::span<const unsigned char> desired,std::span<const ParityOrientationEdge> edges) {
    using Id=std::size_t;
    if(desired.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("parity orientation vertex count");
    const int n=static_cast<int>(desired.size());
    std::vector<unsigned char> need(desired.begin(),desired.end());
    for(auto x:need) if(x>1) throw std::invalid_argument("nonbinary outdegree parity");
    std::vector<std::vector<Id>> graph(n);
    std::vector<bool> reversed(edges.size());
    for(Id id=0;id<edges.size();++id) {
        const auto [u,v,fixed]=edges[id];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("parity orientation edge");
        switch(fixed) {
            case EdgeOrientation::Free:
                if(u!=v) {graph[u].push_back(id);graph[v].push_back(id);}
                [[fallthrough]];
            case EdgeOrientation::Forward:
                need[u]^=1;break;
            case EdgeOrientation::Backward:
                reversed[id]=true;need[v]^=1;break;
            default: throw std::invalid_argument("invalid edge orientation flag");
        }
    }
    std::vector<Id> parent_edge(n,edges.size());
    std::vector<bool> seen(n);
    std::vector<int> component;
    auto other=[&](Id id,int v) {return edges[id].u==v?edges[id].v:edges[id].u;};
    for(int root=0;root<n;++root) if(!seen[root]) {
        component.assign(1,root);seen[root]=true;
        for(Id i=0;i<component.size();++i) {
            const int u=component[i];
            for(Id id:graph[u]) {
                const int v=other(id,u);
                if(seen[v]) continue;
                seen[v]=true;parent_edge[v]=id;component.push_back(v);
            }
        }
        for(Id i=component.size();i-->1;) {
            const int u=component[i];
            if(!need[u]) continue;
            const Id id=parent_edge[u];
            reversed[id]=true;
            need[other(id,u)]^=1;
        }
        if(need[root]) return {false,{},std::move(component)};
    }
    return {true,std::move(reversed),{}};
}

inline OutdegreeParityOrientation orient_even_outdegree(
    int n,std::span<const ParityOrientationEdge> edges) {
    if(n<0) throw std::invalid_argument("negative parity orientation size");
    return orient_outdegree_parity(std::vector<unsigned char>(n),edges);
}
}  // namespace eez::daily
