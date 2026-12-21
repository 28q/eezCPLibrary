#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusConvexFlow.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CactusConvexFlow.hpp.html
// Exact bounded convex-cost balances on a cactus multigraph.

#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>
#include "BlockCutForest.hpp"

namespace eez::daily {

using CactusFlowWide = __int128_t;
struct CactusFlowHinge { std::int64_t at, jump; };
struct CactusFlowEdge {
    int u, v;
    std::int64_t lower, upper, left_slope;
    std::span<const CactusFlowHinge> hinges;
};
struct CactusFlowSolution {
    CactusFlowWide cost;
    std::vector<std::int64_t> flow;
};
struct CactusFlowFailure {
    enum Kind { component_balance, bridge_bound, cycle_bounds } kind;
    // A root vertex, bridge edge, or lower-bound edge of a cycle, respectively.
    int first;
    // Upper-bound edge of a cycle, or -1 for the other two kinds.
    int second;
    // Component supply, required bridge flow, or lower-minus-upper cycle gap.
    CactusFlowWide discrepancy;
};
using CactusFlowResult = std::variant<CactusFlowSolution, CactusFlowFailure>;

inline CactusFlowResult cactus_convex_flow(std::span<const std::int64_t> supply,
                                          std::span<const CactusFlowEdge> edges) {
    using W = CactusFlowWide;
    using Failure = CactusFlowFailure;
    const auto limit = std::size_t(std::numeric_limits<int>::max());
    if (supply.size() > limit || edges.size() > limit)
        throw std::length_error("cactus flow graph too large");
    const int n = int(supply.size()), m = int(edges.size());
    const auto bad = [] { throw std::invalid_argument("graph is not a cactus"); };
    constexpr W slope_limit = W(1) << 30;
    std::vector<std::pair<int, int>> ends;
    std::vector<W> right_slope;
    ends.reserve(m);
    right_slope.reserve(m);
    for (const auto& e : edges) {
        if (e.lower > e.upper || e.left_slope < -slope_limit || e.left_slope > slope_limit)
            throw std::invalid_argument("invalid edge bounds or slope");
        W slope = e.left_slope;
        std::int64_t prev = std::numeric_limits<std::int64_t>::min();
        for (const auto h : e.hinges) {
            if (h.at < prev || h.jump < 0 || (slope += h.jump) > slope_limit)
                throw std::invalid_argument("invalid convex hinges or slope");
            prev = h.at;
        }
        right_slope.push_back(slope);
        ends.emplace_back(e.u, e.v);
    }
    const BlockCutForest cut(n, ends);
    std::vector<std::vector<int>> block_edges(cut.blocks().size());
    for (int i = 0; i < m; ++i) block_edges[cut.edge_blocks()[i]].push_back(i);
    std::vector<std::pair<int, int>> local(n);
    struct Arc { int id, sign; }; // sign compared with the input orientation.
    std::vector<Arc> arcs;
    std::vector<std::size_t> cycle_end;
    std::vector<bool> removed(m), in_cycle(m);
    for (std::size_t b = 0; b < block_edges.size(); ++b) {
        const auto& ids = block_edges[b];
        if (ids.size() <= 1) continue;
        const auto& vs = cut.blocks()[b];
        if (ids.size() != vs.size()) bad();
        for (int v : vs) local[v] = {-1,-1};
        const auto add_edge = [&](int v, int i) {
            auto& [a, z] = local[v];
            if (a == -1) a = i;
            else if (z == -1) z = i;
            else bad();
        };
        for (const int i : ids) {
            add_edge(edges[i].u, i);
            add_edge(edges[i].v, i);
        }
        int v = vs.front(), prev = -1;
        const auto start = arcs.size();
        do {
            if (arcs.size() - start == ids.size() || local[v].second < 0) bad();
            const auto [a,z] = local[v];
            const int i = a != prev ? a : z;
            const auto [u,w] = ends[i];
            const int sign = v == u ? 1 : -1;
            arcs.push_back({i,sign});
            in_cycle[i] = true;
            v = sign == 1 ? w : u;
            prev = i;
        } while (v != vs.front());
        if (arcs.size() - start != ids.size()) bad();
        removed[prev] = true;
        cycle_end.push_back(arcs.size());
    }

    std::vector<std::vector<int>> tree(n);
    for (int i = 0; i < m; ++i) if (!removed[i]) {
        const auto [u,v] = ends[i];
        tree[u].push_back(i);
        tree[v].push_back(i);
    }
    std::vector<int> parent(n,-2), parent_edge(n,-1), order;
    std::vector<W> sum(supply.begin(), supply.end()), base(m);
    order.reserve(n);
    for (int root = 0; root < n; ++root) {
        if (parent[root] != -2) continue;
        const auto begin = order.size();
        parent[root] = -1;
        order.push_back(root);
        for (auto j = begin; j < order.size(); ++j) {
            const int u = order[j];
            for (int i : tree[u]) if (i != parent_edge[u]) {
                const auto [a,b] = ends[i];
                const int v = u == a ? b : a;
                parent[v] = u;
                parent_edge[v] = i;
                order.push_back(v);
            }
        }
        for (auto j = order.size(); j > begin+1;) {
            const int v = order[--j], i = parent_edge[v];
            base[i] = ends[i].first == v ? sum[v] : -sum[v];
            sum[parent[v]] += sum[v];
        }
        if (sum[root]) return Failure{Failure::component_balance,root,-1,sum[root]};
    }

    CactusFlowSolution result{0, std::vector<std::int64_t>(m)};
    for (int i = 0; i < m; ++i) if (!in_cycle[i]) {
        if (base[i] < edges[i].lower || base[i] > edges[i].upper)
            return Failure{Failure::bridge_bound,i,-1,base[i]};
        result.flow[i] = std::int64_t(base[i]);
    }
    std::vector<std::pair<W, W>> events;
    std::size_t begin = 0;
    for (auto end : cycle_end) {
        W lo = 0, hi = 0;
        int low_edge = -1, high_edge = -1;
        for (auto j = begin; j < end; ++j) {
            const auto [i,s] = arcs[j];
            const auto& e = edges[i];
            const W l = (s > 0 ? W(e.lower) : -W(e.upper)) - s*base[i];
            const W r = (s > 0 ? W(e.upper) : -W(e.lower)) - s*base[i];
            if (low_edge < 0 || l > lo) { lo = l; low_edge = i; }
            if (high_edge < 0 || r < hi) { hi = r; high_edge = i; }
        }
        if (lo > hi) return Failure{Failure::cycle_bounds,low_edge,high_edge,lo-hi};

        W chosen = lo, slope = 0;
        if (lo < hi) {
            events.clear();
            for (auto j = begin; j < end; ++j) {
                const auto [i,s] = arcs[j];
                slope += s > 0 ? W(edges[i].left_slope) : -right_slope[i];
                for (const auto h : edges[i].hinges) {
                    const W t = s*(W(h.at)-base[i]);
                    if (t <= lo) slope += h.jump;
                    else if (t <= hi && h.jump) events.emplace_back(t,h.jump);
                }
            }
            if (slope < 0) {
                chosen = hi;
                std::sort(events.begin(), events.end());
                for (const auto& [t,d] : events) {
                    slope += d;
                    if (slope >= 0) { chosen = t; break; }
                }
            }
        }
        for (auto j = begin; j < end; ++j) {
            const auto [i,s] = arcs[j];
            result.flow[i] = std::int64_t(base[i] + s*chosen);
        }
        begin = end;
    }
    const auto positive = [](W x) { return x > 0 ? x : 0; };
    for (int i = 0; i < m; ++i) {
        const auto& e = edges[i];
        const W f = result.flow[i];
        result.cost += W(e.left_slope)*f;
        for (const auto h : e.hinges)
            result.cost += W(h.jump)*(positive(f-h.at)-positive(-W(h.at)));
    }
    return result;
}

} // namespace eez::daily
