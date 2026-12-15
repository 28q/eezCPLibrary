#pragma once
// eez CP Library: https://github.com/28q/eezCPLibrary

#include <algorithm>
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
    constexpr int inf=std::numeric_limits<int>::max();
    if(nl<0 || nr<0) throw std::invalid_argument("negative bipartite size");
    if (nl>inf-2-nr || edges.size()>std::size_t(inf))
        throw std::length_error("bipartite graph too large");
    std::vector<std::vector<int>> adj(nl);
    for(int id=0;id<int(edges.size());++id) {
        auto [u,v]=edges[id];
        if(u<0 || u>=nl || v<0 || v>=nr)
            throw std::out_of_range("invalid bipartite endpoint");
        adj[u].push_back(id);
    }

    std::vector<int> left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;
    std::vector<std::size_t> cursor(nl);
    // Hopcroft-Karp; find the shortest augmenting length in left-vertex layers.
    for (;;) {
        std::fill(dist.begin(),dist.end(),inf);
        queue.clear();
        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}
        int limit=inf;
        for(std::size_t i=0;i<queue.size();++i) {
            int u=queue[i];
            if(dist[u]>=limit) break;
            for(int id:adj[u]) {
                int other=right[edges[id].second];
                if(other==-1) limit=dist[u]+1;
                else {
                    int w=edges[other].first;
                    if(dist[w]==inf) {dist[w]=dist[u]+1;queue.push_back(w);}
                }
            }
        }
        if(limit==inf) break;
        std::fill(cursor.begin(),cursor.end(),0);
        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0) {
            stack.clear(); path.clear(); stack.push_back(start);
            while(!stack.empty()) {
                int u=stack.back();
                if(cursor[u]==adj[u].size()) {
                    dist[u]=inf;
                    stack.pop_back();
                    if(!path.empty()) path.pop_back();
                    continue;
                }
                int id=adj[u][cursor[u]++], other=right[edges[id].second];
                if(other==-1) {
                    if(dist[u]+1!=limit) continue;
                    path.push_back(id);
                    for(int e:path) {
                        auto [a,b]=edges[e];
                        left[a]=right[b]=e;
                    }
                    break;
                }
                const int w=edges[other].first;
                if(dist[u]+1<limit && dist[w]==dist[u]+1) {
                    path.push_back(id);
                    stack.push_back(w);
                }
            }
        }
    }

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
    std::vector<int> finish,component(n,-1);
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
    stack.clear();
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
    for(int id:left) if(id!=-1) result.matching.push_back(id);
    result.status.reserve(edges.size());
    for(int id=0;id<int(edges.size());++id) {
        auto [u,v]=edges[id];
        result.status.push_back(component[u]==component[nl+v] ? MatchingEdge::optional :
                                left[u]==id ? MatchingEdge::forced : MatchingEdge::never);
    }
    return result;
}

} // namespace eez::daily
