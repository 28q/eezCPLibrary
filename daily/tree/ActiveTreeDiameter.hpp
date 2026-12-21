#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ActiveTreeDiameter.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/ActiveTreeDiameter.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "TreeDiameter.hpp"
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ActiveTreeDiameterResult { int u,v; std::int64_t distance; };
struct FarthestActiveTreeVertex { int vertex; std::int64_t distance; };

class ActiveTreeDiameter {
    using I = std::int64_t;
    using Id = std::size_t;
    using Pair = ActiveTreeDiameterResult;
    HeavyLightDecomposition tree;
    std::vector<I> depth;
    std::vector<Pair> data;

    static std::vector<std::pair<int,int>> endpoints(std::span<const TreeLengthEdge> edges) {
        std::vector<std::pair<int,int>> out;
        out.reserve(edges.size());
        for (auto [u,v,w] : edges) out.emplace_back(u,v);
        return out;
    }
    void check(int u) const {
        if (u < 0 || u >= tree.size()) throw std::out_of_range("active diameter vertex");
    }
    I distance(int u,int v) const {
        const auto d = depth[tree.lca(u,v)];
        return (depth[u]-d)+(depth[v]-d);
    }
    Pair merge(Pair a,Pair b) const {
        if (a.u < 0) return b;
        if (b.u < 0) return a;
        Pair best = a.distance >= b.distance ? a : b;
        // A farthest member of a vertex subset is one of its diameter endpoints.
        for (int u : {a.u,a.v}) for (int v : {b.u,b.v}) {
            const I d = distance(u,v);
            if (d > best.distance) best = {u,v,d};
        }
        return best;
    }

public:
    ActiveTreeDiameter(int n,std::span<const TreeLengthEdge> edges,int root = 0)
        : tree(n,endpoints(edges),root), depth(n) {
        if (static_cast<Id>(n) > data.max_size()/2) throw std::length_error("active diameter table");
        data.assign(2*static_cast<Id>(n),Pair{-1,-1,0});
        I total = 0;
        std::vector<I> above(n);
        for (auto [u,v,w] : edges) {
            if (w < 0) throw std::invalid_argument("negative active diameter edge length");
            if (w > std::numeric_limits<I>::max()-total)
                throw std::overflow_error("sum of active diameter edge lengths");
            total += w;
            above[tree.parent(u) == v ? u : v] = w;
        }
        for (int i = 1; i < n; ++i) {
            const int v = tree.vertex_at(i);
            depth[v] = depth[tree.parent(v)]+above[v];
        }
    }
    bool active(int v) const {
        check(v);
        return data[static_cast<Id>(tree.size())+v].u >= 0;
    }
    bool set_active(int v,bool enabled = true) {
        if (active(v) == enabled) return false;
        Id p = static_cast<Id>(tree.size())+v;
        data[p] = enabled ? Pair{v,v,0} : Pair{-1,-1,0};
        for (p /= 2; p; p /= 2) data[p] = merge(data[2*p],data[2*p+1]);
        return true;
    }
    std::optional<ActiveTreeDiameterResult> diameter() const {
        if (data.empty() || data[1].u < 0) return std::nullopt;
        return data[1];
    }
    std::optional<FarthestActiveTreeVertex> farthest(int v) const {
        check(v);
        const auto d = diameter();
        if (!d) return std::nullopt;
        const I a = distance(v,d->u), b = distance(v,d->v);
        return a >= b ? FarthestActiveTreeVertex{d->u,a} : FarthestActiveTreeVertex{d->v,b};
    }
};

} // namespace eez::daily
