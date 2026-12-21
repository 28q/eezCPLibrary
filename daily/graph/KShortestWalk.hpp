#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KShortestWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/KShortestWalk.hpp.html

#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

// Eppstein sidetracks, with lazy sorted enumeration for any source.
class KShortestWalk {
public:
    using Cost=std::uint64_t;
    struct Edge { int from,to; Cost weight; };
    struct Walk { Cost cost; std::size_t handle; };

private:
    struct Node { Cost extra; int edge,left,right,rank; };
    std::vector<Edge> edges;
    int target;
    std::vector<Cost> dist;
    std::vector<bool> reached;
    std::vector<int> successor,root;
    std::vector<Node> arena{{0,-1,0,0,0}};

    static bool fits(Cost a,Cost b) {
        return a<=std::numeric_limits<Cost>::max()-b;
    }
    int new_node(Node h) {
        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("sidetrack heap exceeds int index");
        const int i=int(arena.size());
        arena.push_back(h);
        return i;
    }
    int meld(int a,int b,bool persistent) {
        if (!a || !b) return a?a:b;
        if (std::pair{arena[b].extra,arena[b].edge}<std::pair{arena[a].extra,arena[a].edge})
            std::swap(a,b);
        Node h=arena[a]; // recursive meld may grow the arena
        h.right=meld(h.right,b,persistent);
        if (arena[h.left].rank<arena[h.right].rank) std::swap(h.left,h.right);
        h.rank=arena[h.right].rank+1;
        if (persistent) return new_node(h);
        arena[a]=h;
        return a;
    }

public:
    KShortestWalk(int n,std::vector<Edge> input,int t)
        : edges(std::move(input)),target(t) {
        if (t<0 || t>=n) throw std::invalid_argument("invalid walk target");
        if (edges.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many walk edges");
        dist.resize(n);
        reached.resize(n);
        successor.assign(n,-1);
        root.resize(n);
        std::vector<int> order;
        {
            std::vector<std::vector<int>> incoming(n);
            for(int i=0;i<int(edges.size());++i) {
                auto [u,v,w]=edges[i];
                if(u<0 || u>=n || v<0 || v>=n)
                    throw std::out_of_range("invalid edge endpoint");
                incoming[v].push_back(i);
            }
            using Item=std::pair<Cost,int>;
            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
            q.emplace(0,t);
            reached[t]=true;
            while(!q.empty()) {
                auto [d,v]=q.top(); q.pop();
                if(d!=dist[v]) continue;
                order.push_back(v);
                for(int id:incoming[v]) {
                    auto [u,unused,w]=edges[id];
                    if(!fits(d,w)) continue;
                    const Cost nd=d+w;
                    if(reached[u] && nd>=dist[u]) continue;
                    reached[u]=true;
                    dist[u]=nd;
                    successor[u]=id; // the head finalized strictly before u
                    q.emplace(nd,u);
                }
            }
        }
        arena.reserve(edges.size()+1);
        for(int id=0;id<int(edges.size());++id) {
            auto [u,v,w]=edges[id];
            if(!reached[u] || !reached[v] || successor[u]==id || !fits(w,dist[v]))
                continue;
            int p=new_node({w+dist[v]-dist[u],id,0,0,1});
            root[u]=meld(root[u],p,false);
        }
        for(int u:order) if(successor[u]!=-1)
            root[u]=meld(root[u],root[edges[successor[u]].to],true);
    }

    class Enumerator {
        friend class KShortestWalk;
        const KShortestWalk* index;
        int source;
        bool started=false;
        struct Path { std::size_t previous; int edge; };
        std::vector<Path> emitted;
        // order breaks equal-cost ties without imposing a path-length bound.
        using Item=std::tuple<Cost,std::size_t,int,std::size_t>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;
        std::size_t order=0;

        Enumerator(const KShortestWalk& graph,int s) : index(&graph),source(s) {}
        void offer(Cost base,int node,std::size_t previous,Cost subtract=0) {
            if(node && fits(base-subtract,index->arena[node].extra))
                pending.emplace(base-subtract+index->arena[node].extra,
                                order++,node,previous);
        }

    public:
        std::optional<Walk> next() {
            if(!index->reached[source]) return std::nullopt;
            if(!started) {
                started=true;
                emitted.push_back({0,-1});
                Cost shortest=index->dist[source];
                offer(shortest,index->root[source],0);
                return Walk{shortest,0};
            }
            if(pending.empty()) return std::nullopt;
            auto [cost,unused,node,previous]=pending.top();
            pending.pop();
            auto h=index->arena[node];
            const std::size_t handle=emitted.size();
            emitted.push_back({previous,h.edge});
            offer(cost,h.left,previous,h.extra);
            offer(cost,h.right,previous,h.extra);
            offer(cost,index->root[index->edges[h.edge].to],handle);
            return Walk{cost,handle};
        }

        // A handle belongs to this enumerator; witness storage is allocated
        // only for this call, not for every emitted walk.
        std::vector<int> edge_ids(std::size_t handle) const {
            if(handle>=emitted.size()) throw std::out_of_range("invalid walk handle");
            std::vector<int> detours,answer;
            for(std::size_t h=handle;h;h=emitted[h].previous)
                detours.push_back(emitted[h].edge);
            int u=source;
            auto follow=[&](int v) {
                while(u!=v) {
                    int id=index->successor[u];
                    answer.push_back(id);
                    u=index->edges[id].to;
                }
            };
            for(auto i=detours.rbegin();i!=detours.rend();++i) {
                auto edge=index->edges[*i];
                follow(edge.from);
                answer.push_back(*i);
                u=edge.to;
            }
            follow(index->target);
            return answer;
        }
    };

    Enumerator enumerate(int source) const & {
        if(source<0 || source>=int(dist.size())) throw std::out_of_range("invalid walk source");
        return Enumerator(*this,source);
    }
    Enumerator enumerate(int) const && = delete;
};

} // namespace eez::daily
