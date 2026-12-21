#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ReplacementPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ReplacementPaths.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Fixed endpoints, positive-weight undirected multigraph.
// -1 denotes no path. Sum of input weights must fit in long long.
class ReplacementPaths {
public:
    using Weight = long long;
    struct Edge { int u, v; Weight weight; };
private:
    using D = unsigned long long;
    static constexpr D inf = D(std::numeric_limits<Weight>::max()) + 1;
    static D plus(D a, D b) { return a == inf || b == inf ? inf : std::min(inf, a + b); }
    static Weight out(D d) { return d == inf ? -1 : Weight(d); }
    struct Search {
        std::vector<D> dist;
        std::vector<int> parent, order;
    };
    std::vector<Edge> edges;
    std::vector<D> ds, dt, deleted;
    std::vector<int> path_index;
    D original = inf;

public:
    ReplacementPaths(int n, std::vector<Edge> input, int s, int t)
        : edges(std::move(input)), path_index(edges.size(), -1) {
        if (s < 0 || s >= n || t < 0 || t >= n)
            throw std::invalid_argument("invalid endpoint");
        if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many edges");
        std::vector<std::vector<std::pair<int,int>>> adj(n);
        D sum = 0;
        for (int i = 0; i < int(edges.size()); ++i) {
            auto [u, v, w] = edges[i];
            if (u < 0 || u >= n || v < 0 || v >= n || w <= 0)
                throw std::invalid_argument("invalid edge");
            sum = plus(sum, D(w));
            if (sum == inf) throw std::overflow_error("edge weight sum");
            adj[u].emplace_back(v, i);
            adj[v].emplace_back(u, i);
        }
        auto search = [&](int root) {
            Search a{std::vector<D>(n, inf), std::vector<int>(n, -1), {}};
            using Item = std::pair<D,int>;
            std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
            a.dist[root] = 0;
            q.emplace(0, root);
            while (!q.empty()) {
                auto [d, v] = q.top();
                q.pop();
                if (d != a.dist[v]) continue;
                a.order.push_back(v);
                for (auto [u, id] : adj[v]) {
                    D x = plus(d, D(edges[id].weight));
                    if (x >= a.dist[u]) continue;
                    a.dist[u] = x;
                    a.parent[u] = id;
                    q.emplace(x, u);
                }
            }
            return a;
        };
        auto a = search(s), b = search(t);
        ds = std::move(a.dist);
        dt = std::move(b.dist);
        original = ds[t];
        deleted.assign(edges.size(), original);
        if (s == t || original == inf) return;
        auto other = [&](int id, int u) {
            return edges[id].u == u ? edges[id].v : edges[id].u;
        };
        std::vector<int> path;
        for (int v = t; v != s;) {
            path.push_back(v);
            int id = a.parent[v], u = other(id, v);
            b.parent[u] = id; // force exactly the same shortest path in both trees
            v = u;
        }
        path.push_back(s);
        std::reverse(path.begin(), path.end());
        const int k = int(path.size()) - 1;
        std::vector<int> first(n, -1), last(n, -1);
        for (int i = 0; i <= k; ++i) {
            first[path[i]] = last[path[i]] = i;
            if (i > 0) path_index[a.parent[path[i]]] = i-1;
        }
        for (int v : a.order)
            if (last[v] == -1) last[v] = last[other(a.parent[v], v)];
        for (int v : b.order)
            if (first[v] == -1) first[v] = first[other(b.parent[v], v)];

        // Range chmin with point queries after all offers.
        std::size_t width = 1;
        while (width < std::size_t(k)) width *= 2;
        std::vector<D> best(2 * width, inf);
        auto offer = [&](int u, int v, Weight w) {
            if (last[u] < 0 || first[v] <= last[u]) return;
            std::size_t l = last[u], r = first[v];
            D d = plus(plus(ds[u], D(w)), dt[v]);
            for (l += width, r += width; l < r; l /= 2, r /= 2) {
                if (l % 2) { best[l] = std::min(best[l], d); ++l; }
                if (r % 2) { --r; best[r] = std::min(best[r], d); }
            }
        };
        for (int id = 0; id < int(edges.size()); ++id) if (path_index[id] < 0) {
            auto [u, v, w] = edges[id];
            offer(u, v, w);
            offer(v, u, w);
        }
        for (std::size_t i = 2; i < 2 * width; ++i)
            best[i] = std::min(best[i], best[i/2]);
        for (int i = 1; i <= k; ++i)
            deleted[a.parent[path[i]]] = best[width+i-1];
    }

    Weight distance() const { return out(original); }
    Weight without(int id) const { return out(deleted.at(id)); }

    // Independent modification of one edge. Throws if the finite optimum
    // after modification does not fit in long long.
    Weight reweighted(int id, Weight w) const {
        if (w < 0) throw std::invalid_argument("negative new edge weight");
        auto [u, v, old] = edges.at(id);
        if (original == inf) return -1;
        if (w >= old) {
            if (path_index[id] < 0) return out(original);
            D d = std::min(deleted[id], plus(original - D(old), D(w)));
            if (d == inf && deleted[id] == inf)
                throw std::overflow_error("reweighted distance");
            return out(d);
        }
        return out(std::min({original, plus(plus(ds[u], D(w)), dt[v]),
            plus(plus(ds[v], D(w)), dt[u])}));
    }
};

} // namespace eez::daily
