#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestPath.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct WeightedArc { int to; std::int64_t cost; };
using WeightedDigraph = std::vector<std::vector<WeightedArc>>;
struct ShortestPaths {
    std::vector<std::optional<std::int64_t>> dist;
    std::vector<int> parent; // -1 at sources and unreachable vertices
    std::vector<int> path(int to) const {
        if (!dist.at(to)) return {};
        std::vector<int> vs;
        for (int v = to; v != -1; v = parent[v]) vs.push_back(v);
        std::reverse(vs.begin(), vs.end()); return vs;
    }
};

inline ShortestPaths bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& sources) {
    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);
    std::queue<int> q;
    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : g[v]) if (!r.dist.at(u)) {
            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);
        }
    }
    return r;
}
inline ShortestPaths bfs(const std::vector<std::vector<int>>& g, int source) {
    return bfs(g, std::vector<int>{source});
}

namespace shortest_path_detail {
using Item = std::pair<std::int64_t,int>;
template<class Push, class Pop, class Empty>
ShortestPaths search(const WeightedDigraph& g, const std::vector<int>& sources,
                     bool binary, Push push, Pop pop, Empty empty) {
    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);
    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s}, 0); }
    while (!empty()) {
        auto [d,v] = pop();
        if (d != *r.dist[v]) continue;
        for (auto [w,c] : g[v]) {
            auto& best = r.dist.at(w);
            if (c < 0 || (binary && c > 1)) throw std::invalid_argument("edge cost");
            if (c > std::numeric_limits<std::int64_t>::max() - d) continue;
            if (!best || d+c < *best) {
                best = d+c; r.parent[w] = v; push(Item{*best,w}, c);
            }
        }
    }
    return r;
}
} // namespace shortest_path_detail

inline ShortestPaths dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {
    using namespace shortest_path_detail;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    return search(g, sources, false, [&](Item x, auto){q.push(x);},
                  [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});
}
inline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {
    return dijkstra(g, std::vector<int>{source});
}
inline ShortestPaths zero_one_bfs(const WeightedDigraph& g, const std::vector<int>& sources) {
    using namespace shortest_path_detail;
    std::deque<Item> q;
    return search(g, sources, true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},
                  [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return q.empty();});
}
inline ShortestPaths zero_one_bfs(const WeightedDigraph& g, int source) {
    return zero_one_bfs(g, std::vector<int>{source});
}
} // namespace eez::daily
