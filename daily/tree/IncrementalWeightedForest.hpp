#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/IncrementalWeightedForest.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/IncrementalWeightedForest.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct WeightedForestDiameter { int u,v; std::int64_t distance; };
struct WeightedForestFarthest { int vertex; std::int64_t distance; };

// Only links between distinct components. Existing edges never change.
class IncrementalWeightedForest {
    using I = std::int64_t;
    int columns;
    std::vector<int> component,parent_size,level,up;
    std::vector<I> depth,total;
    std::vector<WeightedForestDiameter> diam;
    std::vector<std::vector<std::pair<int,I>>> adj;

    static std::size_t valid(int n) {
        if (n < 0) throw std::invalid_argument("negative incremental forest size");
        return static_cast<std::size_t>(n);
    }
    void check(int u) const {
        if (u < 0 || static_cast<std::size_t>(u) >= component.size())
            throw std::out_of_range("incremental forest vertex");
    }
    int& ancestor(int u,int j) { return up[static_cast<std::size_t>(u)*columns+j]; }
    int ancestor(int u,int j) const { return up[static_cast<std::size_t>(u)*columns+j]; }
    int root(int u) const {
        while (component[u] != u) u = component[u];
        return u;
    }
    int climb(int u,int steps) const {
        for (int j = 0; steps; ++j,steps >>= 1) if (steps&1) u = ancestor(u,j);
        return u;
    }
    int lca(int u,int v) const {
        if (level[u] < level[v]) std::swap(u,v);
        u = climb(u,level[u]-level[v]);
        if (u == v) return u;
        for (int j = columns; j-- > 0;) if (ancestor(u,j) != ancestor(v,j)) {
            u = ancestor(u,j); v = ancestor(v,j);
        }
        return ancestor(u,0);
    }
    I distance_in_tree(int u,int v) const {
        const I h = depth[lca(u,v)];
        return (depth[u]-h)+(depth[v]-h);
    }
    WeightedForestFarthest far(int u,const WeightedForestDiameter& a) const {
        const auto x = distance_in_tree(u,a.u), y = distance_in_tree(u,a.v);
        return x >= y ? WeightedForestFarthest{a.u,x} : WeightedForestFarthest{a.v,y};
    }

public:
    explicit IncrementalWeightedForest(int n)
        : columns(std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(valid(n)))))),
          component(n),parent_size(n,1),level(n),depth(n),total(n),diam(n),adj(n) {
        if (static_cast<std::size_t>(n) > up.max_size()/columns)
            throw std::length_error("incremental forest lifting table");
        up.resize(static_cast<std::size_t>(n)*columns);
        std::iota(component.begin(),component.end(),0);
        for (int v = 0; v < n; ++v) {
            diam[v] = {v,v,0};
            for (int j = 0; j < columns; ++j) ancestor(v,j) = v;
        }
    }
    bool connected(int u,int v) const { check(u); check(v); return root(u) == root(v); }
    int component_size(int v) const { check(v); return parent_size[root(v)]; }
    WeightedForestDiameter diameter(int v) const { check(v); return diam[root(v)]; }
    WeightedForestFarthest farthest(int v) const { return far(v,diameter(v)); }

    bool link(int u,int v,I length = 1) {
        check(u); check(v);
        if (length < 0) throw std::invalid_argument("negative forest edge length");
        int a = root(u), b = root(v);
        if (a == b) return false;
        constexpr I limit = std::numeric_limits<I>::max();
        if (length > limit-total[a] || total[b] > limit-total[a]-length)
            throw std::overflow_error("sum of component edge lengths");
        if (parent_size[a] < parent_size[b]) { std::swap(a,b); std::swap(u,v); }

        const auto x = far(u,diam[a]), y = far(v,diam[b]);
        WeightedForestDiameter d{x.vertex,y.vertex,x.distance+length+y.distance};
        if (diam[a].distance > d.distance) d = diam[a];
        if (diam[b].distance > d.distance) d = diam[b];

        // Rebuild rooted information in the smaller component, starting at
        // the new attachment vertex, before adding the bridge to adjacency.
        struct Visit { int x,p; I edge; };
        std::vector<Visit> queue{ {v,u,length} };
        queue.reserve(parent_size[b]);
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto [z,p,w] = queue[i];
            level[z] = level[p]+1;
            depth[z] = depth[p]+w;
            ancestor(z,0) = p;
            for (int j = 1; j < columns; ++j)
                ancestor(z,j) = ancestor(ancestor(z,j-1),j-1);
            for (auto [next,cost] : adj[z]) if (next != p) queue.push_back({next,z,cost});
        }
        adj[u].emplace_back(v,length); adj[v].emplace_back(u,length);
        component[b] = a; parent_size[a] += parent_size[b];
        total[a] += total[b]+length; diam[a] = d;
        return true;
    }
    std::optional<I> distance(int u,int v) const {
        if (!connected(u,v)) return std::nullopt;
        return distance_in_tree(u,v);
    }
    std::optional<int> kth_on_path(int u,int v,int k) const {
        if (!connected(u,v) || k < 0) return std::nullopt;
        const int a = lca(u,v),l = level[u]-level[a],r = level[v]-level[a];
        if (k > l+r) return std::nullopt;
        return k <= l ? climb(u,k) : climb(v,l+r-k);
    }
};

} // namespace eez::daily
