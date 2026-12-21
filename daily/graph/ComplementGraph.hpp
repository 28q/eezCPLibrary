#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ComplementGraph.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ComplementGraph.hpp.html
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// The input describes the original graph, not its potentially dense complement.
class ComplementGraph {
    std::vector<std::vector<int>> adj_;
    void check(int v) const {
        if (v < 0 || std::size_t(v) >= adj_.size()) throw std::out_of_range("complement graph vertex");
    }

    std::vector<int> remaining() const {
        std::vector<int> rest(adj_.size());
        std::iota(rest.begin(), rest.end(), 0);
        return rest;
    }

    template<class Discover>
    void scan(std::vector<int>& queue, std::vector<int>& rest,
              std::vector<int>& stamp, Discover discover) const {
        for (std::size_t j = 0; j < queue.size(); ++j) {
            int u = queue[j];
            for (int v : adj_[u]) stamp[v] = u;
            for (std::size_t i = 0; i < rest.size();) {
                int v = rest[i];
                if (stamp[v] == u) { ++i; continue; }
                rest[i] = rest.back(); rest.pop_back();
                discover(u,v);
                queue.push_back(v);
            }
        }
    }

public:
    struct Components {
        std::vector<int> component;
        std::vector<std::vector<int>> groups;
    };
    struct BFS {
        std::vector<int> distance, parent;
    };

    ComplementGraph(int n, std::span<const std::pair<int,int>> edges) {
        if (n < 0) throw std::invalid_argument("negative graph size");
        adj_.resize(n);
        for (auto [u,v] : edges) {
            check(u); check(v);
            if (u != v) { adj_[u].push_back(v); adj_[v].push_back(u); }
        }
    }

    Components components() const {
        auto rest = remaining();
        std::vector<int> stamp(adj_.size(),-1), component(adj_.size());
        Components c{std::move(component), {}};
        while (!rest.empty()) {
            int root = rest.back(); rest.pop_back();
            int id = int(c.groups.size());
            c.component[root] = id;
            c.groups.push_back({root});
            scan(c.groups.back(), rest, stamp, [&](int, int v) { c.component[v] = id; });
        }
        return c;
    }

    BFS bfs(int s) const {
        check(s);
        auto rest = remaining();
        rest[s] = rest.back(); rest.pop_back();
        std::vector<int> stamp(adj_.size(),-1), queue{s};
        BFS b{std::vector<int>(adj_.size(),-1), std::vector<int>(adj_.size(),-1)};
        b.distance[s] = 0;
        scan(queue, rest, stamp, [&](int u, int v) {
            b.distance[v] = b.distance[u] + 1;
            b.parent[v] = u;
        });
        return b;
    }
};

} // namespace eez::daily
