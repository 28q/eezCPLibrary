#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MaxFlow.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Dinic's algorithm with an explicit DFS stack.
class MaxFlow {
    struct Arc { int to; long long cap; };
    std::vector<std::vector<std::size_t>> adj_;
    std::vector<Arc> arcs_;

    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= adj_.size())
            throw std::out_of_range("max-flow vertex");
    }

public:
    struct Edge { int from, to; long long capacity, flow; };

    explicit MaxFlow(int n) {
        if (n < 0) throw std::invalid_argument("negative graph size");
        adj_.resize(n);
    }

    std::size_t add_edge(int u, int v, long long cap) {
        check(u); check(v);
        if (cap < 0) throw std::invalid_argument("negative capacity");
        const auto i = arcs_.size();
        adj_[u].push_back(i); adj_[v].push_back(i + 1);
        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});
        return i / 2;
    }

    std::size_t edge_count() const { return arcs_.size() / 2; }
    Edge edge(std::size_t i) const {
        if (i >= edge_count()) throw std::out_of_range("max-flow edge");
        const auto &a = arcs_[2 * i], &b = arcs_[2 * i + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }

    // Returns the additional flow, up to limit, in the current residual network.
    long long flow(int s, int t, long long limit = std::numeric_limits<long long>::max()) {
        check(s); check(t);
        if (s == t || limit < 0) throw std::invalid_argument("invalid max-flow terminals or limit");
        std::vector<int> level(adj_.size());
        std::vector<std::size_t> next(adj_.size()), path;
        std::vector<long long> cap;
        long long sent = 0;
        while (sent < limit) {
            std::fill(level.begin(), level.end(), -1);
            std::queue<int> q;
            q.push(s); level[s] = 0;
            while (!q.empty()) {
                const int u = q.front(); q.pop();
                for (auto i : adj_[u]) {
                    auto [v, c] = arcs_[i];
                    if (c > 0 && level[v] == -1) {
                        level[v] = level[u] + 1;
                        q.push(v);
                    }
                }
            }
            if (level[t] == -1) break;
            std::fill(next.begin(), next.end(), 0);
            while (sent < limit) {
                path.clear(); cap.clear(); cap.push_back(limit - sent);
                int u = s;
                while (u != t) {
                    auto& p = next[u];
                    while (p < adj_[u].size()) {
                        auto [v, c] = arcs_[adj_[u][p]];
                        if (c > 0 && level[v] == level[u] + 1) break;
                        ++p;
                    }
                    if (p == adj_[u].size()) {
                        if (path.empty()) break;
                        u = arcs_[path.back() ^ 1].to;
                        path.pop_back(); cap.pop_back();
                        ++next[u];
                    } else {
                        auto i = adj_[u][p];
                        path.push_back(i);
                        cap.push_back(std::min(cap.back(), arcs_[i].cap));
                        u = arcs_[i].to;
                    }
                }
                if (u != t) break;
                const auto f = cap.back();
                for (auto i : path) {
                    arcs_[i].cap -= f;
                    arcs_[i ^ 1].cap += f;
                }
                sent += f;
            }
        }
        return sent;
    }

    // Source-side reachability in the current residual graph.
    std::vector<bool> min_cut(int s) const {
        check(s);
        std::vector<bool> reachable(adj_.size());
        std::queue<int> q;
        q.push(s); reachable[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto i : adj_[u]) {
                auto [v, c] = arcs_[i];
                if (c > 0 && !reachable[v]) {
                    reachable[v] = true;
                    q.push(v);
                }
            }
        }
        return reachable;
    }
};

} // namespace eez::daily
