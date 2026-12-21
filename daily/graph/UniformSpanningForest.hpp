#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UniformSpanningForest.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/UniformSpanningForest.hpp.html
#include <cstddef>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UniformSpanningForest {
    std::vector<int> roots,parent;
    std::vector<std::size_t> parent_edge,edges;
};

template<std::uniform_random_bit_generator RNG>
UniformSpanningForest sample_uniform_spanning_forest(
    int n,std::span<const std::pair<int,int>> edges,RNG& rng) {
    using Id=std::size_t;
    if(n<0) throw std::invalid_argument("negative spanning forest size");
    const Id nil=edges.size();
    std::vector<std::vector<Id>> adjacency(n);
    for(Id i=0;i<edges.size();++i) {
        auto [u,v]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("spanning forest edge");
        if(u!=v) {adjacency[u].push_back(i);adjacency[v].push_back(i);}
    }
    auto other=[&](Id e,int u){return edges[e].first==u?edges[e].second:edges[e].first;};
    UniformSpanningForest result{{},std::vector<int>(n,-1),std::vector<Id>(n,nil),{}};
    std::vector<bool> seen(n),fixed(n);
    std::vector<int> queue;
    for(int s=0;s<n;++s) if(!seen[s]) {
        queue.assign(1,s);seen[s]=fixed[s]=true;result.roots.push_back(s);
        Id nonloop_edges=0;
        for(Id j=0;j<queue.size();++j) {
            const int u=queue[j];
            for(Id e:adjacency[u]) {
                const int v=other(e,u);
                if(u<v) ++nonloop_edges;
                if(!seen[v]) {seen[v]=true;queue.push_back(v);result.parent_edge[v]=e;}
            }
        }
        // A tree component has only one possible outcome; no walk is needed.
        if(nonloop_edges==queue.size()-1) for(Id j=1;j<queue.size();++j) {
            const int v=queue[j];
            const Id e=result.parent_edge[v];
            result.parent[v]=other(e,v);result.edges.push_back(e);fixed[v]=true;
        }
    }
    for(int s=0;s<n;++s) if(!fixed[s]) {
        int u=s;
        while(!fixed[u]) {
            const auto& choices=adjacency[u];
            const Id at=std::uniform_int_distribution<Id>(0,choices.size()-1)(rng);
            const Id e=choices[at];
            result.parent_edge[u]=e;
            u=other(e,u);
        }
        // Following last departures from s gives chronological loop erasure.
        for(u=s;!fixed[u];u=result.parent[u]) {
            const Id e=result.parent_edge[u];
            result.parent[u]=other(e,u);
            result.edges.push_back(e);fixed[u]=true;
        }
    }
    return result;
}
}  // namespace eez::daily
