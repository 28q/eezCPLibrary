#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AdditiveTreeReconstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/AdditiveTreeReconstruction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AdditiveTreeEdge { int u,v; std::uint64_t twice_length; };
struct AdditiveTree { int vertex_count; std::vector<AdditiveTreeEdge> edges; };

// Labels 0..n-1 remain vertices; new unlabeled branch points follow them.
inline std::optional<AdditiveTree> reconstruct_additive_tree(
    std::span<const std::vector<std::int64_t>> distance) {
    using U=std::uint64_t;
    using Id=std::size_t;
    if(distance.size()>static_cast<Id>(std::numeric_limits<int>::max()/2))
        throw std::length_error("additive tree vertex count");
    const int n=static_cast<int>(distance.size());
    for(const auto& row:distance) if(row.size()!=distance.size())
        throw std::invalid_argument("additive tree matrix must be square");
    for(int i=0;i<n;++i) {
        if(distance[i][i]!=0) return std::nullopt;
        for(int j=0;j<i;++j) if(distance[i][j]<0 || distance[i][j]!=distance[j][i]) return std::nullopt;
    }
    if(!n) return AdditiveTree{0,{}};
    std::vector<int> parent(n,-1);
    std::vector<U> depth(n);
    for(int x=1;x<n;++x) {
        // Each candidate is twice the depth of the projection onto root->i.
        // One old root-to-label path contains the actual attachment point.
        const U dx=distance[0][x];
        U at_depth=0;
        int reference=0;
        for(int i=0;i<x;++i) {
            const U di=distance[0][i],dix=distance[i][x];
            if(dx+di<dix) return std::nullopt;
            const U candidate=dx+di-dix;
            if(candidate>2*std::min(dx,di)) return std::nullopt;
            if(candidate>at_depth) {at_depth=candidate;reference=i;}
        }
        int p=reference;
        while(depth[p]>at_depth && depth[parent[p]]>=at_depth) p=parent[p];
        if(depth[p]>at_depth) {
            const int split=static_cast<int>(parent.size());
            const int above=parent[p];
            parent.push_back(above);
            depth.push_back(at_depth);
            parent[p]=split;p=split;
        }
        parent[x]=p;depth[x]=2*dx;
    }
    const int count=static_cast<int>(parent.size());
    AdditiveTree out{count,{}};
    out.edges.reserve(count-1);
    std::vector<std::vector<std::pair<int,U>>> g(count);
    for(int i=1;i<count;++i) {
        const int p=parent[i];
        const U w=depth[i]-depth[p];
        out.edges.push_back({p,i,w});
        g[p].emplace_back(i,w);g[i].emplace_back(p,w);
    }
    // For nonadditive input the projection can still build a tree. Verify
    // the reconstructed distances, saturating above any representable target.
    constexpr U inf=std::numeric_limits<U>::max();
    std::vector<U> dist(count);
    std::vector<std::pair<int,int>> queue;
    for(int s=0;s<n;++s) {
        queue.assign(1,{s,-1});dist[s]=0;
        for(Id i=0;i<queue.size();++i) {
            const auto [u,p]=queue[i];
            for(auto [v,w]:g[u]) if(v!=p) {
                dist[v]=w>inf-dist[u]?inf:dist[u]+w;
                queue.emplace_back(v,u);
            }
        }
        for(int v=0;v<s;++v) if(dist[v]!=2*U(distance[s][v])) return std::nullopt;
    }
    return out;
}

}  // namespace eez::daily
