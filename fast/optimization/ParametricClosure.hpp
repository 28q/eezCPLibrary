#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ParametricClosure.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/ParametricClosure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::closure {
struct Item { long long profit, cost; };
struct Penalty { int from, to; long long cost; };

struct Threshold {
    long long num, den;
    // At an exact breakpoint choose the minimum or maximum optimal set.
    bool selected(long long p, long long q = 1, bool include_ties = false) const {
        if (q <= 0) throw std::invalid_argument("positive denominator required");
        const auto a = __int128_t(p) * den, b = __int128_t(num) * q;
        return include_ties ? a <= b : a < b;
    }
};

namespace detail {
using Z = __int128_t;
struct Link { int from, to; long long cost; }; // -1 for a hard implication
struct Part { std::vector<int> ids; std::vector<Link> edges; };

// Dinic with an explicit path stack, including the last residual BFS.
class Flow {
    struct Arc { int to; std::size_t rev; Z cap; };
    std::vector<std::vector<Arc>> g;
    std::vector<std::size_t> next;
    std::vector<int> level, path;

    bool bfs(int s, int t) {
        std::fill(level.begin(),level.end(),-1);
        path.assign(1,s);
        level[s] = 0;
        for (std::size_t i = 0; i < path.size(); ++i) {
            const int u = path[i];
            for (const auto& e : g[u]) if (e.cap && level[e.to] < 0) {
                level[e.to] = level[u] + 1;
                path.push_back(e.to);
            }
        }
        return level[t] >= 0;
    }

public:
    explicit Flow(int n) : g(n), next(n), level(n) {}
    void add(int a, int b, Z cap) {
        if (a == b || !cap) return;
        const auto i = g[a].size(), j = g[b].size();
        g[a].push_back({b,j,cap});
        g[b].push_back({a,i,0});
    }

    void cut(int s, int t) {
        while (bfs(s,t)) {
            std::fill(next.begin(),next.end(),0);
            path.assign(1,s);
            while (!path.empty()) {
                const int u = path.back();
                if (u == t) {
                    Z d = g[s][next[s]].cap;
                    for (int v : path) if (v != t) d = std::min(d,g[v][next[v]].cap);
                    std::size_t keep = path.size();
                    for (std::size_t j = 0; j+1 < path.size(); ++j) {
                        const int v = path[j];
                        auto& e = g[v][next[v]];
                        e.cap -= d;
                        g[e.to][e.rev].cap += d;
                        if (!e.cap) keep = std::min(keep,j+1);
                    }
                    path.resize(keep);
                    continue;
                }
                auto& j = next[u];
                while (j < g[u].size() && (!g[u][j].cap || level[g[u][j].to] != level[u]+1)) ++j;
                if (j == g[u].size()) {
                    level[u] = -1;
                    path.pop_back();
                } else path.push_back(g[u][j].to);
            }
        }
    }
    bool inside(int v) const { return level[v] >= 0; }
};
} // namespace detail

// Maximize profit - lambda * cost - outgoing penalties subject to hard arcs.
// All costs of items are positive. Every vertex leaves the optimal set once.
inline std::vector<Threshold> solve(
    const std::vector<Item>& items, const std::vector<Penalty>& soft = {},
    const std::vector<std::pair<int,int>>& hard = {}) {
    using detail::Z;
    constexpr Z limit = std::numeric_limits<long long>::max();
    if (items.size() > std::size_t(std::numeric_limits<int>::max()-2))
        throw std::length_error("too many items");
    const int n = static_cast<int>(items.size());
    std::vector<Threshold> answer(n);
    if (!n && soft.empty() && hard.empty()) return answer;
    Z budget = 0, cost = 0;
    std::vector<long long> a;
    detail::Part all;
    for (int i = 0; i < n; ++i) {
        const auto [x,y] = items[i];
        if (y <= 0) throw std::invalid_argument("positive item cost required");
        budget += x < 0 ? -Z(x) : Z(x);
        cost += y;
        a.push_back(x);
        all.ids.push_back(i);
    }
    auto check = [n](int u, int v) {
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("invalid item");
    };
    for (auto [u,v,c] : soft) {
        check(u,v);
        if (c < 0) throw std::invalid_argument("negative penalty");
        budget += c;
        if (u != v && c) all.edges.push_back({u,v,c});
    }
    if (budget > limit || cost > limit) throw std::overflow_error("closure numeric budget exceeded");
    for (auto [u,v] : hard) {
        check(u,v);
        if (u != v) all.edges.push_back({u,v,-1});
    }

    std::vector<detail::Part> todo;
    todo.push_back(std::move(all));
    std::vector<int> pos(n);
    std::vector<unsigned char> selected(n);
    while (!todo.empty()) {
        auto part = std::move(todo.back());
        todo.pop_back();
        const int m = static_cast<int>(part.ids.size());
        long long p = 0, q = 0;
        for (int i = 0; i < m; ++i) {
            const int v = part.ids[i];
            pos[v] = i;
            p += a[v];
            q += items[v].cost;
        }
        // At lambda = p/q, choosing all and choosing none are tied.
        const auto d = std::gcd(p,q);
        p /= d;
        q /= d;
        if (m == 1) {
            answer[part.ids[0]] = {p,q};
            continue;
        }
        const int s = m, t = m+1;
        detail::Flow network(m+2);
        Z inf = 1;
        for (int v : part.ids) {
            const Z w = Z(q)*a[v] - Z(p)*items[v].cost;
            if (w > 0) {
                network.add(s,pos[v],w);
                inf += w;
            } else network.add(pos[v],t,-w);
        }
        for (auto [u,v,c] : part.edges) network.add(pos[u],pos[v], c < 0 ? inf : Z(q)*c);
        network.cut(s,t);
        detail::Part below, above;
        for (int v : part.ids) {
            selected[v] = network.inside(pos[v]);
            (selected[v] ? above : below).ids.push_back(v);
        }
        if (above.ids.empty()) {
            for (int v : part.ids) answer[v] = {p,q};
            continue;
        }
        if (below.ids.empty()) throw std::logic_error("non-minimal minimum cut");
        for (const auto& e : part.edges) {
            const int u = e.from, v = e.to;
            if (selected[u] == selected[v]) {
                (selected[u] ? above : below).edges.push_back(e);
            } else if (selected[u]) {
                // Below p/q, u is fixed in; above, v is fixed out.
                // Each child uses at most one endpoint adjustment per edge.
                if (e.cost < 0) throw std::logic_error("implication crossed");
                a[u] -= e.cost;
                a[v] += e.cost;
            }
        }
        todo.push_back(std::move(below));
        todo.push_back(std::move(above));
    }
    return answer;
}
} // namespace eez::fast::closure
