#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ConvexCostFlow.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast::convex_flow {
struct Arc {
    int from, to;
    long long lower, upper;
};
struct Solution {
    __int128_t cost;
    std::vector<long long> flow;
};

namespace detail {
using Wide = __int128_t;

// Optimize on the fiber of flows with the same divergence as x.
// Each directed residual half-edge stores the cost for one block, not per unit.
template<class F>
void optimize(int n, const std::vector<Arc>& edges, std::vector<long long>& x, F cost) {
    const int m = int(edges.size());
    constexpr Wide inf = Wide(1) << 124;
    long long width = 0;
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        const auto [u,v,l,h] = edges[i];
        if (l == h) continue;
        width = std::max(width,h-l);
        adj[u].push_back(2*i);
        adj[v].push_back(2*i+1);
    }
    std::vector<Wide> price(n), dist(n,inf), marginal(2*m);
    std::vector<int> pred(n), excess(n), touched;
    auto to = [&](int a) { return (a&1) ? edges[a/2].from : edges[a/2].to; };
    for (long long d = std::bit_floor(static_cast<unsigned long long>(width)); d; d >>= 1) {
        for (auto& p : price) p = p/2 - (p%2 < 0);
        auto refresh = [&](int i) {
            const auto& e = edges[i];
            const long long v = x[i];
            Wide here = cost(i,v);
            marginal[2*i] = e.upper-v >= d ? Wide(cost(i,v+d))-here : inf;
            marginal[2*i+1] = v-e.lower >= d ? Wide(cost(i,v-d))-here : inf;
        };
        auto push = [&](int a) {
            x[a/2] += (a&1) ? -d : d;
            refresh(a/2);
        };
        // Convexity and dual feasibility at 2d imply adjacent d-block
        // reduced costs sum to at least -1. At most one can be negative.
        for (int i = 0; i < m; ++i) {
            refresh(i);
            const auto [u,v,l,h] = edges[i];
            int a = 2*i;
            Wide diff = price[u]-price[v];
            if (marginal[a]+diff >= 0) {
                if (marginal[a+1]-diff >= 0) continue;
                ++a;
            }
            --excess[to(a^1)];
            ++excess[to(a)];
            push(a);
        }

        // Count imbalance in blocks, so even an LLONG_MAX capacity per
        // incident edge gives at most m units of positive excess in total.
        using Item = std::pair<Wide,int>;
        for (int s = 0; s < n; ++s) while (excess[s] > 0) {
            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
            q.emplace(0,s);
            dist[s] = 0;
            touched.push_back(s);
            int t = -1;
            while (!q.empty()) {
                const auto [du,u] = q.top();
                q.pop();
                if (du != dist[u]) continue;
                if (excess[u] < 0) { t = u; break; }
                for (int a : adj[u]) if (marginal[a] != inf) {
                    const int v = to(a);
                    Wide reduced = marginal[a]+price[u]-price[v];
                    if (reduced < 0) throw std::invalid_argument("nonconvex cost");
                    Wide nd = du+reduced;
                    if (nd >= dist[v]) continue;
                    if (dist[v] == inf) touched.push_back(v);
                    dist[v] = nd;
                    pred[v] = a;
                    q.emplace(nd,v);
                }
            }
            if (t < 0) throw std::logic_error("no residual correction");
            // Truncate distances at dist[t] then subtract it globally.
            // Unsettled labels therefore need no update.
            const Wide cut = dist[t];
            for (int v : touched) {
                if (dist[v] < cut) price[v] += dist[v]-cut;
                dist[v] = inf;
            }
            touched.clear();
            --excess[s];
            ++excess[t];
            for (int v = t; v != s; v = to(pred[v]^1)) push(pred[v]);
        }
    }
}
} // namespace detail

// supply[v] is outgoing minus incoming flow.
// cost(i,x) returns total cost (not marginal) of assigning x to edge i.
// Its first differences must be nondecreasing on [lower,upper].
template<class CostFunction>
std::optional<Solution> solve(const std::vector<long long>& supply,
                              const std::vector<Arc>& edges, CostFunction cost) {
    using detail::Wide;
    using Value = std::remove_cvref_t<std::invoke_result_t<CostFunction&,int,long long>>;
    static_assert(std::is_integral_v<Value> && std::is_signed_v<Value> &&
                  sizeof(Value) <= sizeof(long long), "signed 64-bit or narrower costs required");
    constexpr unsigned limit = 1u << 24;
    if (supply.size() > limit || edges.size() > limit)
        throw std::length_error("network too large");
    int n = int(supply.size()), m = int(edges.size());
    Wide balance = 0, budget = 0;
    for (long long b : supply) {
        balance += b;
        budget += b < 0 ? -Wide(b) : Wide(b);
    }
    for (auto [u,v,l,h] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("invalid endpoint");
        if (l < 0 || h < l) throw std::invalid_argument("invalid bounds");
        budget += l;
    }
    if (budget > std::numeric_limits<long long>::max())
        throw std::overflow_error("supply/lower budget exceeded");
    if (balance != 0) return std::nullopt;

    std::vector<long long> need(supply), x;
    x.reserve(m);
    for (auto [u,v,l,h] : edges) {
        x.push_back(l);
        need[u] -= l;
        need[v] += l;
    }
    // Phase I: keep divergence fixed while minimizing artificial flow.
    if (std::any_of(need.begin(),need.end(),[](long long b) { return b != 0; })) {
        auto star = edges;
        for (int i = 0; i < n; ++i) if (need[i] != 0) {
            Arc a = need[i] > 0 ? Arc{i,n,0,need[i]} : Arc{n,i,0,-need[i]};
            star.push_back(a);
            x.push_back(a.upper);
        }
        detail::optimize(n+1,star,x,[m](int i,long long f) { return i < m ? 0LL : f; });
        for (int i = m; i < int(x.size()); ++i) if (x[i]) return std::nullopt;
        x.resize(m);
    }
    detail::optimize(n,edges,x,std::ref(cost));
    Wide answer = 0;
    for (int i = 0; i < m; ++i) answer += cost(i,x[i]);
    return Solution{answer,std::move(x)};
}
} // namespace eez::fast::convex_flow
