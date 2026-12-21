#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/NegativeEdgeSSSP.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/NegativeEdgeSSSP.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::negative_sssp {
using Weight = __int128_t;
struct Edge { int from, to; long long weight; };
enum class State { unreachable, finite, minus_infinity };
struct Result {
    int source, cover_size;
    std::vector<State> state;
    std::vector<Weight> distance;
    std::vector<int> parent, parent_edge;
    std::optional<std::vector<int>> path(int t) const {
        if (t < 0 || std::size_t(t) >= state.size()) throw std::out_of_range("invalid target");
        if (state[t] != State::finite) return std::nullopt;
        std::vector<int> ids;
        for (; t != source; t = parent[t]) ids.push_back(parent_edge[t]);
        std::reverse(ids.begin(),ids.end());
        return ids;
    }
};

// Select a minimum number of tail and head copies covering all negative arcs.
// A tail event occurs before its assigned negative arc, a head event after.
// Between consecutive events all remaining arcs are nonnegative.
inline Result solve(int n, const std::vector<Edge>& edges, int source, int cover_limit = 64) {
    using V = std::vector<int>;
    using D = std::vector<Weight>;
    constexpr Weight inf = Weight(1) << 126;
    if (n < 0 || cover_limit < 0) throw std::invalid_argument("negative dimensions");
    if (source < 0 || source >= n) throw std::out_of_range("invalid source");
    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many edges");
    std::vector<V> adj(n);
    for (int i = 0; i < int(edges.size()); ++i) {
        const auto& e = edges[i];
        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n)
            throw std::out_of_range("invalid edge");
        adj[e.from].push_back(i);
    }

    // Augment a bipartite matching by BFS; the last failed search gives a cover.
    V left(n,-1), right(n,-1), prev(n), queue;
    std::vector<unsigned char> seen(n);
    int k = 0;
    for (;;) {
        std::fill(prev.begin(),prev.end(),-1);
        std::fill(seen.begin(),seen.end(),0);
        queue.clear();
        for (int i = 0; i < n; ++i) if (left[i] < 0) {
            seen[i] = 1;
            queue.push_back(i);
        }
        int last = -1;
        for (std::size_t j = 0; j < queue.size() && last < 0; ++j) {
            const int u = queue[j];
            for (int id : adj[u]) {
                const auto& e = edges[id];
                const int v = e.to;
                if (e.weight >= 0 || prev[v] >= 0) continue;
                prev[v] = u;
                if (right[v] < 0) { last = v; break; }
                seen[right[v]] = 1;
                queue.push_back(right[v]);
            }
        }
        if (last < 0) break;
        if (++k > cover_limit) throw std::length_error("negative endpoint cover too large");
        while (last >= 0) {
            const int u = prev[last], old = left[u];
            left[u] = last;
            right[last] = u;
            last = old;
        }
    }

    V vertex;
    for (int i = 0; i < n; ++i) {
        left[i] = right[i] = -1;
        if (!seen[i]) {
            left[i] = int(vertex.size());
            vertex.push_back(i);
        }
    }
    const int tails = int(vertex.size());
    for (int i = 0; i < n; ++i) if (prev[i] >= 0) {
        right[i] = int(vertex.size());
        vertex.push_back(i);
    }
    std::vector<V> assigned(k);
    for (int id = 0; id < int(edges.size()); ++id) {
        const auto& e = edges[id];
        if (e.weight < 0) assigned[left[e.from] >= 0 ? left[e.from] : right[e.to]].push_back(id);
    }

    auto seed = [&](D& d, int h, Weight start) {
        if (h >= tails) d[vertex[h]] = std::min(d[vertex[h]],start);
        else for (int id : assigned[h]) {
            const auto& e = edges[id];
            d[e.to] = std::min(d[e.to],start+e.weight);
        }
    };
    auto dijkstra = [&](D& d) {
        using Key = std::pair<Weight,int>;
        std::priority_queue<Key,std::vector<Key>,std::greater<Key>> heap;
        for (int i = 0; i < n; ++i) if (d[i] != inf) heap.emplace(d[i],i);
        while (!heap.empty()) {
            auto [du,u] = heap.top();
            heap.pop();
            if (du != d[u]) continue;
            for (int id : adj[u]) {
                const auto& e = edges[id];
                if (e.weight >= 0 && d[e.to] > du+e.weight) {
                    d[e.to] = du+e.weight;
                    heap.emplace(d[e.to],e.to);
                }
            }
        }
    };
    auto finish = [&](const D& d) {
        D row(k,inf);
        for (int h = 0; h < tails; ++h) row[h] = d[vertex[h]];
        for (int h = tails; h < k; ++h) for (int id : assigned[h]) {
            const auto& e = edges[id];
            if (d[e.from] != inf) row[h] = std::min(row[h],d[e.from]+e.weight);
        }
        return row;
    };

    D d(n,inf);
    d[source] = 0;
    std::vector<unsigned char> bad(n);
    // On easy edge orders, a few ordinary relaxations are much cheaper
    // than one Dijkstra per event. An unchanged pass certifies optimality.
    bool settled = false;
    for (int round = 0; round < 16; ++round) {
        bool changed = false;
        for (auto [u,v,w] : edges) if (d[u] != inf && d[u]+w < d[v]) {
            d[v] = d[u]+w;
            changed = true;
        }
        if (!changed) { settled = true; break; }
    }
    if (!settled) {
        std::fill(d.begin(),d.end(),inf);
        d[source] = 0;
        dijkstra(d);
        D best = finish(d);
        std::vector<D> leg;
        D temp(n,inf);
        for (int i = 0; i < k; ++i) {
            std::fill(temp.begin(),temp.end(),inf);
            seed(temp,i,0);
            dijkstra(temp);
            leg.push_back(finish(temp));
        }
        // Synchronous passes bound every represented walk by (k+1)(n+1)
        // original edges, even if a reachable negative cycle exists.
        queue.clear();
        for (int pass = 0; pass < k; ++pass) {
            D next = best;
            for (int i = 0; i < k; ++i) if (best[i] != inf)
                for (int j = 0; j < k; ++j) if (leg[i][j] != inf)
                    next[j] = std::min(next[j],best[i]+leg[i][j]);
            if (next == best) break;
            if (pass == k-1) {
                for (int i = 0; i < k; ++i) if (next[i] < best[i] && !bad[vertex[i]]) {
                    bad[vertex[i]] = 1;
                    queue.push_back(vertex[i]);
                }
            } else best.swap(next);
        }
        for (std::size_t i = 0; i < queue.size(); ++i)
            for (int id : adj[queue[i]]) {
                const int v = edges[id].to;
                if (!bad[v]) { bad[v] = 1; queue.push_back(v); }
            }

        if (k) {
            std::fill(d.begin(),d.end(),inf);
            d[source] = 0;
            for (int i = 0; i < k; ++i)
                if (best[i] != inf && !bad[vertex[i]]) seed(d,i,best[i]);
            dijkstra(d);
        }
    }
    Result out{source,k,std::vector<State>(n),std::move(d),V(n,-1),V(n,-1)};
    for (int i = 0; i < n; ++i) {
        out.state[i] = bad[i] ? State::minus_infinity :
            out.distance[i] == inf ? State::unreachable : State::finite;
        if (out.state[i] != State::finite) out.distance[i] = 0;
    }
    // Select an acyclic predecessor tree in the tight-edge subgraph.
    queue.clear();
    if (!bad[source]) queue.push_back(source);
    for (std::size_t j = 0; j < queue.size(); ++j) {
        const int u = queue[j];
        for (int id : adj[u]) {
            const auto& e = edges[id];
            const int v = e.to;
            if (v != source && out.state[v] == State::finite && out.parent[v] < 0 &&
                out.distance[u]+e.weight == out.distance[v]) {
                out.parent[v] = u;
                out.parent_edge[v] = id;
                queue.push_back(v);
            }
        }
    }
    return out;
}
} // namespace eez::fast::negative_sssp
