#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DisjointDirectedPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DisjointDirectedPaths.hpp.html
#include "MaxFlow.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
enum class PathDisjointness { edge, internal_vertex };
struct DisjointPath { std::vector<int> vertices; std::vector<std::size_t> edge_ids; };
struct DisjointPathCertificate {
    std::vector<DisjointPath> paths;
    std::vector<int> cut_vertices;
    std::vector<std::size_t> cut_edges;
};

inline DisjointPathCertificate maximum_disjoint_directed_paths(
    int n,std::span<const std::pair<int,int>> edges,int source,int target,
    PathDisjointness mode=PathDisjointness::edge) {
    using Id=std::size_t;
    if (n<0) throw std::invalid_argument("negative disjoint graph size");
    auto check=[&](int x) { if (x<0 || x>=n) throw std::out_of_range("disjoint path endpoint"); };
    check(source); check(target);
    if (source==target) throw std::invalid_argument("expected distinct terminals");
    const bool split=mode==PathDisjointness::internal_vertex;
    if (split && n>std::numeric_limits<int>::max()/2) throw std::length_error("split graph too large");
    auto in=[&](int v) { return split ? 2*v : v; };
    auto out=[&](int v) { return split ? 2*v+1 : v; };
    MaxFlow network(split ? 2*n : n);
    if (split) for (int v=0;v<n;++v) if (v!=source && v!=target) network.add_edge(in(v),out(v),1);
    const Id unused=std::numeric_limits<Id>::max();
    std::vector<Id> flow_id(edges.size(),unused);
    for (Id e=0;e<edges.size();++e) {
        const auto [u,v]=edges[e]; check(u); check(v);
        if (u!=v && v!=source && u!=target) flow_id[e]=network.add_edge(out(u),in(v),1);
    }
    const auto value=network.flow(out(source),in(target));
    const auto side=network.min_cut(out(source));
    DisjointPathCertificate result;
    if (split) for (int v=0;v<n;++v) if (v!=source && v!=target && side[in(v)] && !side[out(v)])
        result.cut_vertices.push_back(v);
    std::vector<std::vector<Id>> used(n);
    for (Id e=0;e<edges.size();++e) if (flow_id[e]!=unused) {
        const auto [u,v]=edges[e];
        if (side[out(u)] && !side[in(v)]) result.cut_edges.push_back(e);
        if (network.edge(flow_id[e]).flow) used[u].push_back(e);
    }
    std::vector<int> position(n,-1);
    std::vector<int> path;
    std::vector<Id> path_edges;
    for (long long k=0;k<value;++k) {
        position[source]=0; path.push_back(source);
        while (path.back()!=target) {
            const int u=path.back();
            const Id e=used[u].back(); used[u].pop_back();
            const int v=edges[e].second;
            if (position[v]<0) {
                position[v]=static_cast<int>(path.size());
                path.push_back(v); path_edges.push_back(e);
            } else {
                while (path.back()!=v) {
                    position[path.back()]=-1;
                    path.pop_back(); path_edges.pop_back();
                }
            }
        }
        result.paths.push_back({path,path_edges});
        for (int v:path) position[v]=-1;
        path.clear(); path_edges.clear();
    }
    return result;
}
}  // namespace eez::daily
