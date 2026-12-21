#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html

#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BipartiteMatching {
    // Edge ID at each vertex, or -1 if it is unmatched.
    std::vector<int> left_edge, right_edge;
    std::vector<int> edge_ids, left_cover, right_cover;
};

inline BipartiteMatching bipartite_matching(
    int nl,int nr,std::span<const std::pair<int,int>> edges) {
    constexpr int inf=std::numeric_limits<int>::max();
    if(nl<0 || nr<0) throw std::invalid_argument("negative bipartite size");
    if (nl==inf || edges.size()>std::size_t(inf))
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

    // From free left vertices, traverse unmatched L->R and matched R->L arcs.
    std::vector<bool> reach_l(nl), reach_r(nr);
    queue.clear();
    for (int u=0;u<nl;++u) if (left[u]==-1) {
        reach_l[u]=true;
        queue.push_back(u);
    }
    for (std::size_t i=0;i<queue.size();++i) {
        int u=queue[i];
        for (int e:adj[u]) {
            int v=edges[e].second;
            if (e==left[u] || reach_r[v]) continue;
            reach_r[v]=true;
            if (right[v]!=-1) {
                int w=edges[right[v]].first;
                if (!reach_l[w]) { reach_l[w]=true; queue.push_back(w); }
            }
        }
    }
    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};
    for (int u=0;u<nl;++u) {
        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);
        if (!reach_l[u]) result.left_cover.push_back(u);
    }
    for (int v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);
    return result;
}

} // namespace eez::daily
