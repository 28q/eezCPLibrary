#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KShortestSimplePaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/KShortestSimplePaths.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct SimplePathEdge { int from,to; std::int64_t weight; };
struct SimplePath {
    std::int64_t weight;
    std::vector<int> vertices;
    std::vector<std::size_t> edges;
};

// Yen's algorithm, directed nonnegative graph. Equal weights have unspecified order.
inline std::vector<SimplePath> k_shortest_simple_paths(
    int n,std::span<const SimplePathEdge> edges,int source,int target,std::size_t k) {
    using Id=std::size_t;
    using W=std::int64_t;
    const auto max=std::numeric_limits<W>::max();
    if (n<0) throw std::invalid_argument("negative path graph size");
    auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range("simple path vertex"); };
    check(source); check(target);
    std::vector<std::vector<Id>> adj(n);
    for (Id i=0;i<edges.size();++i) {
        const auto [u,v,w]=edges[i];
        check(u); check(v);
        if (w<0) throw std::invalid_argument("simple path edge is negative");
        adj[u].push_back(i);
    }
    if (!k) return {};
    std::vector<bool> blocked_vertex(n),blocked_edge(edges.size());
    auto shortest=[&](int start)->std::optional<SimplePath> {
        using Item=std::pair<W,int>;
        auto greater=[](const Item& a,const Item& b) { return a>b; };
        std::priority_queue<Item,std::vector<Item>,decltype(greater)> queue(greater);
        std::vector<W> dist(n);
        std::vector<bool> known(n);
        std::vector<Id> prev(n,edges.size());
        known[start]=true; queue.emplace(0,start);
        while (!queue.empty()) {
            const auto [x,u]=queue.top(); queue.pop();
            if (dist[u]!=x) continue;
            if (u==target) break;
            for (Id i:adj[u]) {
                const auto [a,v,w]=edges[i]; (void)a;
                if (blocked_vertex[v] || blocked_edge[i] || w>max-x) continue;
                const auto y=x+w;
                if (!known[v] || y<dist[v]) { known[v]=true; dist[v]=y; prev[v]=i; queue.emplace(y,v); }
            }
        }
        if (!known[target]) return std::nullopt;
        SimplePath out{dist[target],{target},{}};
        for (int v=target;v!=start;) {
            const Id i=prev[v];
            out.edges.push_back(i); v=edges[i].from; out.vertices.push_back(v);
        }
        std::reverse(out.edges.begin(),out.edges.end());
        std::reverse(out.vertices.begin(),out.vertices.end());
        return out;
    };
    auto first=shortest(source);
    if (!first) return {};
    auto greater=[](const SimplePath& a,const SimplePath& b) {
        if (a.weight!=b.weight) return a.weight>b.weight;
        return a.edges>b.edges;
    };
    std::priority_queue<SimplePath,std::vector<SimplePath>,decltype(greater)> queue(greater);
    std::set<std::vector<Id>> known;
    known.insert(first->edges);
    std::vector<SimplePath> result;
    result.push_back(std::move(*first));
    while (result.size()<k) {
        const auto& base=result.back();
        const Id len=base.edges.size();
        std::vector<std::vector<Id>> diverging(len);
        for (Id i=0;i<len;++i) diverging[i].push_back(base.edges[i]);
        for (Id j=0;j+1<result.size();++j) {
            const auto& path=result[j].edges;
            Id i=0;
            while (i<len && i<path.size() && base.edges[i]==path[i]) ++i;
            if (i<len && i<path.size()) diverging[i].push_back(path[i]);
        }
        W prefix=0;
        for (Id i=0;i<len;++i) {
            for (Id e:diverging[i]) blocked_edge[e]=true;
            auto spur=shortest(base.vertices[i]);
            if (spur && spur->weight<=max-prefix) {
                spur->weight+=prefix;
                spur->edges.insert(spur->edges.begin(),base.edges.begin(),base.edges.begin()+i);
                if (known.insert(spur->edges).second) {
                    spur->vertices.insert(spur->vertices.begin(),base.vertices.begin(),base.vertices.begin()+i);
                    queue.push(std::move(*spur));
                }
            }
            for (Id e:diverging[i]) blocked_edge[e]=false;
            blocked_vertex[base.vertices[i]]=true;
            prefix+=edges[base.edges[i]].weight;
        }
        for (Id i=0;i<len;++i) blocked_vertex[base.vertices[i]]=false;
        if (queue.empty()) break;
        result.push_back(queue.top()); queue.pop();
    }
    return result;
}
}  // namespace eez::daily
