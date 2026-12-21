#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMatchingAnalysis.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatchingAnalysis.hpp.html

#include "BipartiteMatching.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class MatchingEdge { never, optional, forced };
struct BipartiteMatchingAnalysis {
    std::vector<int> matching;
    std::vector<MatchingEdge> status;
};

// Input edge IDs are their indices, including parallel edges.
inline BipartiteMatchingAnalysis analyze_bipartite_matching(
    int nl,int nr,std::span<const std::pair<int,int>> edges) {
    if (nl<0 || nr<0) throw std::invalid_argument("negative bipartite size");
    if (nl>std::numeric_limits<int>::max()-2-nr)
        throw std::length_error("bipartite graph too large");
    auto match=bipartite_matching(nl,nr,edges);
    const auto& left=match.left_edge;
    const auto& right=match.right_edge;
    // Residual arcs of the unit flow network. Keep source/sink arcs: they
    // account for exchanging which vertices are left unmatched.
    const int s=nl+nr,t=s+1,n=t+1;
    std::vector<std::vector<int>> forward(n),backward(n);
    auto arc=[&](int u,int v,bool matched) {
        if(matched) std::swap(u,v);
        forward[u].push_back(v);
        backward[v].push_back(u);
    };
    for(int u=0;u<nl;++u) arc(s,u,left[u]!=-1);
    for(int v=0;v<nr;++v) arc(nl+v,t,right[v]!=-1);
    for(int id=0;id<int(edges.size());++id) {
        auto [u,v]=edges[id];
        arc(u,nl+v,left[u]==id);
    }

    // Iterative Kosaraju SCC.
    std::vector<bool> seen(n);
    std::vector<int> finish,stack,component(n,-1);
    std::vector<std::pair<int,std::size_t>> dfs;
    for(int v=0;v<n;++v) if(!seen[v]) {
        seen[v]=true; dfs.emplace_back(v,0);
        while(!dfs.empty()) {
            auto& [u,i]=dfs.back();
            if(i==forward[u].size()) {finish.push_back(u);dfs.pop_back();continue;}
            int w=forward[u][i++];
            if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}
        }
    }
    for(auto i=finish.rbegin();i!=finish.rend();++i) if(component[*i]==-1) {
        component[*i]=*i; stack.push_back(*i);
        while(!stack.empty()) {
            int u=stack.back(); stack.pop_back();
            for(int w:backward[u]) if(component[w]==-1) {
                component[w]=*i;
                stack.push_back(w);
            }
        }
    }
    BipartiteMatchingAnalysis result;
    result.matching=std::move(match.edge_ids);
    result.status.reserve(edges.size());
    for(int id=0;id<int(edges.size());++id) {
        auto [u,v]=edges[id];
        result.status.push_back(component[u]==component[nl+v] ? MatchingEdge::optional :
                                left[u]==id ? MatchingEdge::forced : MatchingEdge::never);
    }
    return result;
}

} // namespace eez::daily
