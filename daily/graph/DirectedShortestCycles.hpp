#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedShortestCycles.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedShortestCycles.hpp.html
#include "StronglyConnectedComponents.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DirectedCycleArc { int from,to; long long cost; };
struct MinimumDirectedCycle { long long cost; std::vector<std::size_t> edge_ids; };

class DirectedShortestCycles {
    using Id = std::size_t;
    using U = unsigned long long;
    static constexpr U large = static_cast<U>(std::numeric_limits<long long>::max())+1;
    static constexpr U none = std::numeric_limits<U>::max();
    std::vector<DirectedCycleArc> arcs;
    std::vector<std::vector<Id>> out, in;
    std::vector<int> part, local, size_part;

    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= out.size())
            throw std::out_of_range("directed shortest cycle vertex");
    }
    static U add(U a,long long w) {
        return a == none ? none : static_cast<U>(w) >= large-a ? large : a+static_cast<U>(w);
    }
    std::optional<MinimumDirectedCycle> solve(int s,bool witness) const {
        check(s);
        if (in[s].empty()) return std::nullopt;
        std::vector<U> dist(size_part[part[s]],none);
        std::vector<Id> pred(witness ? dist.size() : 0);
        using Item = std::pair<U,int>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
        dist[local[s]] = 0; q.emplace(0,s);
        while (!q.empty()) {
            auto [d,u] = q.top(); q.pop();
            if (d != dist[local[u]]) continue;
            for (Id id : out[u]) {
                const auto [_,v,w] = arcs[id];
                const U nd = add(d,w);
                if (nd < dist[local[v]]) {
                    dist[local[v]] = nd;
                    if (witness) pred[local[v]] = id;
                    q.emplace(nd,v);
                }
            }
        }
        U best = none;
        Id last = arcs.size();
        for (Id id : in[s]) {
            const U candidate = add(dist[local[arcs[id].from]],arcs[id].cost);
            if (candidate < best) { best = candidate; last = id; }
        }
        if (best == none) return std::nullopt;
        if (best == large) throw std::overflow_error("minimum directed cycle cost overflow");
        MinimumDirectedCycle result{static_cast<long long>(best),{}};
        if (witness) {
            result.edge_ids.push_back(last);
            for (int v = arcs[last].from; v != s;) {
                const Id id = pred[local[v]];
                result.edge_ids.push_back(id);
                v = arcs[id].from;
            }
            std::reverse(result.edge_ids.begin(),result.edge_ids.end());
        }
        return result;
    }

public:
    DirectedShortestCycles(int n,std::span<const DirectedCycleArc> input)
        : arcs(input.begin(),input.end()) {
        if (n < 0) throw std::invalid_argument("negative directed shortest cycle size");
        std::vector<std::vector<int>> graph(n);
        out.resize(n); in.resize(n); local.resize(n);
        for (const auto [u,v,w] : input) {
            check(u); check(v);
            if (w < 0) throw std::invalid_argument("negative directed cycle arc cost");
            graph[u].push_back(v);
        }
        auto scc = scc_ids(graph);
        part = std::move(scc.id);
        size_part.resize(scc.count);
        for (int v = 0; v < n; ++v) local[v] = size_part[part[v]]++;
        for (Id i = 0; i < arcs.size(); ++i) {
            const auto [u,v,w] = arcs[i];
            if (part[u] == part[v]) { out[u].push_back(i); in[v].push_back(i); }
        }
    }
    std::optional<MinimumDirectedCycle> through(int v) const { return solve(v,true); }
    std::vector<std::optional<long long>> costs() const {
        std::vector<std::optional<long long>> answer(out.size());
        for (std::size_t v = 0; v < out.size(); ++v)
            if (auto x = solve(static_cast<int>(v),false)) answer[v] = x->cost;
        return answer;
    }
};

} // namespace eez::daily
