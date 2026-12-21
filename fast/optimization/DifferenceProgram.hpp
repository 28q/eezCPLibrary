#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/DifferenceProgram.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/DifferenceProgram.hpp.html
#include "ConvexCostFlow.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::difference_program {
using Wide = __int128_t;
struct Constraint {
    int from, to;
    long long bound;
    std::optional<long long> penalty = std::nullopt;
};
enum class Status { optimal, infeasible, unbounded };
struct Result {
    Status status;
    Wide objective;
    std::vector<Wide> x;
    std::vector<long long> dual;
    std::vector<int> cycle, ray;
};

namespace detail {
struct Edge { int u,v,id; Wide cost; };
inline Wide magnitude(Wide z) { return z < 0 ? -z : z; }

// Distances from a virtual zero-cost source are feasible potentials unless
// the hard constraints (or supplied residual graph) contain a negative cycle.
inline std::vector<int> potentials(std::vector<Wide>& x,const std::vector<Edge>& g) {
    const int n = int(x.size());
    std::fill(x.begin(),x.end(),0);
    std::vector<int> pred(n);
    int changed = -1;
    for (int round = 0; round < n; ++round) {
        changed = -1;
        for (int j = 0; j < int(g.size()); ++j) {
            const auto& e = g[j];
            if (x[e.u]+e.cost < x[e.v]) {
                x[e.v] = x[e.u]+e.cost;
                pred[e.v] = j;
                changed = e.v;
            }
        }
        if (changed < 0) return {};
    }
    if (changed < 0) return {};
    for (int i = 0; i < n; ++i) changed = g[pred[changed]].u;
    std::vector<int> cycle;
    int u = changed;
    do {
        const auto& e = g[pred[u]];
        cycle.push_back(e.id);
        u = e.u;
    } while (u != changed);
    std::reverse(cycle.begin(),cycle.end());
    return cycle;
}

// A minimum artificial shipment leaves a residual source shore whose
// required net outflow strictly exceeds its outgoing capacity.
inline std::vector<int> recession(std::vector<long long> supply,
                                 std::vector<convex_flow::Arc> edges) {
    int n = int(supply.size()), m = int(edges.size());
    for (int v = 0; v < n; ++v) {
        if (supply[v] > 0) edges.push_back({v,n,0,supply[v]});
        if (supply[v] < 0) edges.push_back({n,v,0,-supply[v]});
    }
    supply.push_back(0);
    auto aux = convex_flow::solve(supply,edges,[&](int j,long long f) {
        return j < m ? 0LL : f;
    });
    if (!aux) throw std::logic_error("missing artificial shipment");
    std::vector<std::vector<int>> adj(n);
    for (int j = 0; j < m; ++j) {
        const auto& e = edges[j];
        if (aux->flow[j] < e.upper) adj[e.from].push_back(e.to);
        if (aux->flow[j] > 0) adj[e.to].push_back(e.from);
    }
    std::vector<int> ray(n), queue;
    for (int j = m; j < int(edges.size()); ++j) {
        if (edges[j].to == n && aux->flow[j] > 0) {
            queue.push_back(edges[j].from);
            ray[edges[j].from] = -1;
        }
    }
    for (std::size_t i = 0; i < queue.size(); ++i)
        for (int v : adj[queue[i]]) if (ray[v] == 0) {
            ray[v] = -1;
            queue.push_back(v);
        }
    return ray;
}
} // namespace detail

// Minimize cost*x over free integer variables. A hard arc enforces
// x[to]-x[from] <= bound; a soft arc adds penalty*max(0,violation).
inline Result solve(const std::vector<long long>& cost,
                    const std::vector<Constraint>& constraints) {
    constexpr std::size_t limit = 1u<<22;
    if (cost.size() > limit || constraints.size() > limit-cost.size())
        throw std::length_error("instance too large");
    int n = int(cost.size()), m = int(constraints.size());
    Wide sum = 0, norm = 0, h = 0, largest = 0;
    for (long long z : cost) {
        sum += z;
        norm += detail::magnitude(z);
        if (z > 0) h += z;
    }
    for (const auto& e : constraints) {
        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n)
            throw std::out_of_range("invalid endpoint");
        if (e.penalty) {
            if (*e.penalty < 0) throw std::invalid_argument("negative penalty");
            h += *e.penalty;
        }
        largest = std::max(largest,detail::magnitude(e.bound));
    }
    constexpr Wide max64 = std::numeric_limits<long long>::max();
    if (norm > max64 || h > max64 || h*largest >= (Wide(1)<<96))
        throw std::overflow_error("coefficient budget exceeded");
    std::vector<detail::Edge> residual;
    std::vector<convex_flow::Arc> edges;
    for (int j = 0; j < m; ++j) {
        const auto& e = constraints[j];
        long long cap = e.penalty.value_or(static_cast<long long>(h));
        if (detail::magnitude(e.bound)*cap > max64)
            throw std::overflow_error("arc cost budget exceeded");
        edges.push_back({e.from,e.to,0,cap});
        if (!e.penalty) residual.push_back({e.from,e.to,j,e.bound});
    }

    std::vector<Wide> x(n);
    auto cycle = detail::potentials(x,residual);
    if (!cycle.empty()) return {Status::infeasible,0,{},{},std::move(cycle),{}};
    if (sum != 0)
        return {Status::unbounded,0,std::move(x),{},{},std::vector<int>(n,sum > 0 ? -1 : 1)};

    // Dual: supply is cost, per-unit arc price is bound. Hard arcs are
    // theoretically unbounded; after deleting nonnegative hard-only
    // cycles, supply plus all soft capacities bounds each remaining flow.
    auto dual = convex_flow::solve(cost,edges,[&](int j,long long f) {
        return constraints[j].bound*f;
    });
    if (!dual)
        return {Status::unbounded,0,std::move(x),{},{},detail::recession(cost,edges)};

    for (int j = 0; j < m; ++j) {
        const auto& e = constraints[j];
        if (e.penalty && dual->flow[j] < *e.penalty)
            residual.push_back({e.from,e.to,j,e.bound});
        if (dual->flow[j] > 0)
            residual.push_back({e.to,e.from,j,-Wide(e.bound)});
    }
    // All hard forward arcs stay in this graph, even when the auxiliary
    // capacity was reached. Any negative cycle would improve the uncapped
    // optimum and then compress to a strictly better capped solution.
    if (!detail::potentials(x,residual).empty())
        throw std::logic_error("negative optimal residual cycle");
    return {Status::optimal,-dual->cost,std::move(x),std::move(dual->flow),{},{}};
}
} // namespace eez::fast::difference_program
