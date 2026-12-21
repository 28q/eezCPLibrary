#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/MaximumWeightConnectedSubtree.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/MaximumWeightConnectedSubtree.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ConnectedSubtreeEdge { int u,v; long long score; };
struct WeightedConnectedSubtree {
    long long score;
    std::vector<int> vertices;
    std::vector<std::size_t> edge_ids;
};

class MaximumWeightConnectedSubtree {
    using I = long long;
    using U = unsigned long long;
    using Id = std::size_t;
    using Link = std::pair<int,Id>;
    std::vector<std::vector<Link>> positive;
    std::vector<I> vertex_best, edge_best;
    std::vector<ConnectedSubtreeEdge> edges;
    int best = -1;

    void check(int v) const {
        if (v < 0 || static_cast<Id>(v) >= vertex_best.size())
            throw std::out_of_range("connected subtree vertex");
    }
    WeightedConnectedSubtree recover(I value,int u,int v = -1,Id required = 0) const {
        std::vector<std::pair<int,int>> todo{ {u,v} };
        WeightedConnectedSubtree ans{value,{},{}};
        if (v >= 0) { todo.emplace_back(v,u); ans.edge_ids.push_back(required); }
        while (!todo.empty()) {
            const auto [x,p] = todo.back(); todo.pop_back();
            ans.vertices.push_back(x);
            for (auto [y,e] : positive[x]) if (y != p) {
                todo.emplace_back(y,x);
                ans.edge_ids.push_back(e);
            }
        }
        return ans;
    }

public:
    MaximumWeightConnectedSubtree(std::span<const I> vertex_scores,
                                  std::span<const ConnectedSubtreeEdge> input)
        : positive(vertex_scores.size()), vertex_best(vertex_scores.begin(),vertex_scores.end()),
          edge_best(input.size()), edges(input.begin(),input.end()) {
        if (vertex_scores.size() > static_cast<Id>(std::numeric_limits<int>::max()))
            throw std::length_error("connected subtree too large");
        const int n = static_cast<int>(vertex_scores.size());
        constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());
        U total = 0;
        auto validate = [&](I w) {
            const U magnitude = w < 0 ? U{0}-static_cast<U>(w) : static_cast<U>(w);
            if (magnitude > limit-total) throw std::overflow_error("sum of absolute subtree scores");
            total += magnitude;
        };
        for (I w : vertex_scores) validate(w);
        std::vector<std::vector<Link>> graph(n);
        for (Id e = 0; e < edges.size(); ++e) {
            const auto [u,v,w] = edges[e];
            check(u); check(v); validate(w);
            graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);
        }
        std::vector<int> parent(n,-2), order;
        std::vector<Id> incoming(n,edges.size());
        for (int r = 0; r < n; ++r) if (parent[r] == -2) {
            parent[r] = -1;
            Id i = order.size();
            order.push_back(r);
            while (i < order.size()) {
                const int u = order[i++];
                for (auto [v,e] : graph[u]) if (e != incoming[u]) {
                    if (parent[v] != -2) throw std::invalid_argument("expected a forest");
                    parent[v] = u; incoming[v] = e;
                    order.push_back(v);
                }
            }
        }
        std::vector<I> down(vertex_best);
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            const int u = *it, p = parent[u];
            if (p < 0) continue;
            const Id e = incoming[u];
            const I gain = edges[e].score+down[u];
            if (gain > 0) {
                down[p] += gain;
                positive[p].emplace_back(u,e);
            }
        }
        for (int u : order) {
            const int p = parent[u];
            vertex_best[u] = down[u];
            if (p >= 0) {
                const Id e = incoming[u];
                const I w = edges[e].score;
                const I outside = vertex_best[p]-std::max<I>(0,w+down[u]);
                const I gain = w+outside;
                edge_best[e] = down[u]+gain;
                if (gain > 0) {
                    vertex_best[u] += gain;
                    positive[u].emplace_back(p,e);
                }
            }
            if (best < 0 || vertex_best[u] > vertex_best[best]) best = u;
        }
    }

    std::optional<I> maximum() const {
        return best < 0 ? std::nullopt : std::optional{vertex_best[best]};
    }
    I through_vertex(int v) const { check(v); return vertex_best[v]; }
    I through_edge(Id e) const { return edge_best.at(e); }
    WeightedConnectedSubtree recover_vertex(int v) const { return recover(through_vertex(v),v); }
    WeightedConnectedSubtree recover_edge(Id e) const {
        const auto w = through_edge(e);
        return recover(w,edges[e].u,edges[e].v,e);
    }
    std::optional<WeightedConnectedSubtree> recover_maximum() const {
        if (best < 0) return std::nullopt;
        return recover_vertex(best);
    }
};

} // namespace eez::daily
