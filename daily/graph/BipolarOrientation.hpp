#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipolarOrientation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipolarOrientation.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BipolarFailure {
    enum class Kind { unreachable, articulation };
    Kind kind;
    int cut, first, second;
};

struct BipolarOrientation {
    std::vector<int> rank, order;
    std::vector<std::optional<std::size_t>> lower_edge, higher_edge;
    std::optional<BipolarFailure> failure;
};

inline BipolarOrientation bipolar_orientation(
    int n, std::span<const std::pair<int, int>> edges, int s, int t) {
    using Size = std::size_t;
    if (n < 0) throw std::invalid_argument("negative bipolar graph size");
    const auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("bipolar vertex outside graph");
    };
    check(s); check(t);
    if (s == t) throw std::invalid_argument("bipolar source and sink must differ");
    const auto fail = [](BipolarFailure::Kind kind, int cut, int a, int b) {
        BipolarOrientation r;
        r.failure = BipolarFailure{kind, cut, a, b};
        return r;
    };
    if (edges.empty()) return fail(BipolarFailure::Kind::unreachable, -1, s, t);

    const Size virtual_st = edges.size();
    struct Arc { int to; Size id; };
    std::vector<std::vector<Arc>> adj(n);
    adj[s].push_back({t, virtual_st});
    adj[t].push_back({s, virtual_st});
    for (Size i = 0; i < edges.size(); ++i) {
        const auto [u, v] = edges[i];
        check(u); check(v);
        if (u == v) throw std::invalid_argument("bipolar orientation does not accept self-loops");
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    constexpr Size none = std::numeric_limits<Size>::max();
    std::vector<int> pre(n, -1), low(n), parent(n, -1), preorder, dfs;
    std::vector<Size> cursor(n), parent_edge(n, none);
    const auto discover = [&](int v) {
        pre[v] = low[v] = static_cast<int>(preorder.size());
        preorder.push_back(v);
        dfs.push_back(v);
    };
    discover(s);
    while (!dfs.empty()) {
        const int v = dfs.back();
        if (cursor[v] == adj[v].size()) {
            dfs.pop_back();
            if (parent[v] >= 0) low[parent[v]] = std::min(low[parent[v]], low[v]);
            continue;
        }
        const auto [w, id] = adj[v][cursor[v]++];
        if (id == parent_edge[v]) continue;
        if (pre[w] >= 0) low[v] = std::min(low[v], pre[w]);
        else {
            parent[w] = v;
            parent_edge[w] = id;
            discover(w);
        }
    }
    for (int v = 0; v < n; ++v)
        if (pre[v] < 0) return fail(BipolarFailure::Kind::unreachable, -1, s, v);
    for (int v : preorder) {
        if (v == s || v == t) continue;
        const int p = parent[v];
        if (low[v] >= pre[p])
            return fail(BipolarFailure::Kind::articulation, p, v, p == s ? t : s);
    }

    // Tarjan's signed list insertion, with low indexed through the DFS preorder.
    std::vector<bool> positive(n);
    std::vector<int> prev(n, -1), next(n, -1);
    next[s] = t;
    prev[t] = s;
    for (int v : preorder) {
        if (v == s || v == t) continue;
        const int p = parent[v];
        if (!positive[preorder[low[v]]]) {
            prev[v] = prev[p]; next[v] = p;
            if (prev[v] >= 0) next[prev[v]] = v;
            prev[p] = v;
            positive[p] = true;
        } else {
            next[v] = next[p]; prev[v] = p;
            if (next[v] >= 0) prev[next[v]] = v;
            next[p] = v;
            positive[p] = false;
        }
    }
    BipolarOrientation result;
    result.rank.resize(n);
    result.order.reserve(n);
    for (int v = s; v >= 0; v = next[v]) {
        result.rank[v] = static_cast<int>(result.order.size());
        result.order.push_back(v);
    }
    result.lower_edge.resize(n);
    result.higher_edge.resize(n);
    for (Size i = 0; i < edges.size(); ++i) {
        auto [u, v] = edges[i];
        if (result.rank[u] > result.rank[v]) std::swap(u, v);
        if (!result.higher_edge[u]) result.higher_edge[u] = i;
        if (!result.lower_edge[v]) result.lower_edge[v] = i;
    }
    return result;
}

} // namespace eez::daily
