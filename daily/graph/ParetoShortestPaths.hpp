#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ParetoShortestPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ParetoShortestPaths.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct ParetoPathEdge { int from,to; std::uint64_t resource,cost; };
struct ParetoPathChoice { std::uint64_t resource,cost; std::size_t handle; };
struct ParetoRoute {
    std::uint64_t resource,cost;
    std::vector<int> vertices;
    std::vector<std::size_t> edges;
};

class ParetoShortestPaths {
    using Id=std::size_t;
    using W=std::uint64_t;
    static constexpr Id nil=std::numeric_limits<Id>::max();
    struct Label { W resource,cost; int vertex; Id prev,edge; };
    std::vector<Label> labels_;
    std::vector<std::map<W,Id>> front_;
    void check(int v) const {
        if (v<0 || static_cast<Id>(v)>=front_.size()) throw std::out_of_range("Pareto path vertex");
    }
    ParetoPathChoice choice(Id id) const { return {labels_[id].resource,labels_[id].cost,id}; }

public:
    ParetoShortestPaths(int n,std::span<const ParetoPathEdge> edges,int source,W resource_limit) {
        if (n<0) throw std::invalid_argument("negative Pareto path size");
        front_.resize(n); check(source);
        std::vector<std::vector<Id>> adj(n);
        for (Id i=0;i<edges.size();++i) {
            check(edges[i].from); check(edges[i].to); adj[edges[i].from].push_back(i);
        }
        using Item=std::tuple<W,W,Id>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;
        auto offer=[&](int v,W a,W b,Id parent,Id e) {
            auto& f=front_[v];
            auto where=f.lower_bound(a);
            if (where!=f.begin() && labels_[std::prev(where)->second].cost<=b) return;
            if (where!=f.end() && where->first==a && labels_[where->second].cost<=b) return;
            while (where!=f.end() && labels_[where->second].cost>=b) where=f.erase(where);
            const Id id=labels_.size();
            labels_.push_back({a,b,v,parent,e}); f.emplace_hint(where,a,id); queue.emplace(b,a,id);
        };
        offer(source,0,0,nil,nil);
        while (!queue.empty()) {
            auto [b,a,id]=queue.top(); queue.pop();
            const int u=labels_[id].vertex;
            const auto current=front_[u].find(a);
            if (current==front_[u].end() || current->second!=id) continue;
            for (Id e:adj[u]) {
                const auto& x=edges[e];
                if (x.resource<=resource_limit-a && x.cost<=std::numeric_limits<W>::max()-b)
                    offer(x.to,a+x.resource,b+x.cost,id,e);
            }
        }
    }
    std::vector<ParetoPathChoice> frontier(int vertex) const {
        check(vertex);
        std::vector<ParetoPathChoice> result;
        for (auto [a,id]:front_[vertex]) { (void)a; result.push_back(choice(id)); }
        return result;
    }
    std::optional<ParetoPathChoice> best_with_budget(int vertex,W budget) const {
        check(vertex);
        auto it=front_[vertex].upper_bound(budget);
        if (it==front_[vertex].begin()) return std::nullopt;
        return choice(std::prev(it)->second);
    }
    ParetoRoute route(Id handle) const {
        const auto& last=labels_.at(handle);
        ParetoRoute result{last.resource,last.cost,{},{}};
        for (Id i=handle;i!=nil;i=labels_[i].prev) {
            result.vertices.push_back(labels_[i].vertex);
            if (labels_[i].edge!=nil) result.edges.push_back(labels_[i].edge);
        }
        std::reverse(result.vertices.begin(),result.vertices.end());
        std::reverse(result.edges.begin(),result.edges.end());
        return result;
    }
};
}  // namespace eez::daily
