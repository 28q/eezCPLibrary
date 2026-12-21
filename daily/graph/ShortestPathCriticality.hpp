#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestPathCriticality.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPathCriticality.hpp.html
#include "DominatorTree.hpp"
#include "ShortestPath.hpp"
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
struct CriticalShortestArc { int from,to; std::int64_t cost; };
struct ShortestPathRequirements { std::vector<int> vertices; std::vector<std::size_t> edges; };

class ShortestPathCriticality {
    int n_,source_;
    std::vector<std::optional<std::int64_t>> dist_;
    std::vector<int> edge_node_,parent_,entry_,exit_;
    std::vector<std::size_t> edge_id_;
    void check(int v) const {
        if (v<0 || v>=n_) throw std::out_of_range("shortest criticality vertex");
    }
    bool dominates(int a,int b) const {
        return a>=0 && entry_[a]>=0 && entry_[a]<=entry_[b] && entry_[b]<exit_[a];
    }
public:
    ShortestPathCriticality(int n,std::span<const CriticalShortestArc> edges,int source)
        :n_(n),source_(source),edge_node_(edges.size(),-1) {
        if (n<0) throw std::invalid_argument("negative shortest criticality size");
        check(source);
        WeightedDigraph g(n);
        for (auto [a,b,w]:edges) {
            check(a);check(b);
            if (w<0) throw std::invalid_argument("negative shortest criticality edge");
            g[a].push_back({b,w});
        }
        dist_=dijkstra(g,source).dist;
        std::vector<std::vector<int>> tight(n);
        for (std::size_t i=0;i<edges.size();++i) {
            const auto [a,b,w]=edges[i];
            if (!dist_[a] || !dist_[b] || *dist_[b]<*dist_[a] || *dist_[b]-*dist_[a]!=w) continue;
            if (tight.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()-1))
                throw std::length_error("too many split shortest edges");
            edge_node_[i]=static_cast<int>(tight.size());
            edge_id_.push_back(i);
            tight[a].push_back(edge_node_[i]); tight.push_back({b});
        }
        if (tight.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("too many shortest vertices");
        parent_=dominator_tree(tight,source);
        std::vector<std::vector<int>> child(tight.size());
        const int size=static_cast<int>(tight.size());
        for (int v=0;v<size;++v) if (parent_[v]>=0 && v!=source) child[parent_[v]].push_back(v);
        entry_.assign(size,-1); exit_.resize(size);
        std::vector<std::pair<int,std::size_t>> stack{{source,0}};
        int timer=0; entry_[source]=timer++;
        while (!stack.empty()) {
            auto& [v,i]=stack.back();
            if (i==child[v].size()) { exit_[v]=timer; stack.pop_back(); }
            else {
                const int w=child[v][i++];
                entry_[w]=timer++; stack.emplace_back(w,0);
            }
        }
    }
    std::optional<std::int64_t> distance(int v) const { check(v); return dist_[v]; }
    bool vertex_required(int target,int vertex) const { check(target);check(vertex);return dominates(vertex,target); }
    bool edge_required(int target,std::size_t id) const { check(target);return dominates(edge_node_.at(id),target); }
    std::optional<ShortestPathRequirements> requirements(int target) const {
        check(target);
        if (!dist_[target]) return std::nullopt;
        ShortestPathRequirements out;
        for (int v=target;;v=parent_[v]) {
            if (v<n_) out.vertices.push_back(v);
            else out.edges.push_back(edge_id_[v-n_]);
            if (v==source_) break;
        }
        std::reverse(out.vertices.begin(),out.vertices.end());
        std::reverse(out.edges.begin(),out.edges.end());
        return out;
    }
};
}  // namespace eez::daily
