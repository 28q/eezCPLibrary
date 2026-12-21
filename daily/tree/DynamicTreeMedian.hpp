#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeMedian.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMedian.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TreeMedianPath { int u,v; bool all_vertices; };

// The minimizing vertices for sum(mass[x]*distance(v,x)), for any positive edge lengths.
class DynamicTreeMedian {
    using W = std::uint64_t;
    HeavyLightDecomposition tree;
    std::vector<W> mass;
    FenwickTree<W> fenwick;
    W total = 0;
    int root;

    static int size_checked(std::size_t size) {
        if (size > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("dynamic tree median size");
        return static_cast<int>(size);
    }
    int lowest(int v,W threshold) const {
        int l = 0,r = tree.depth(v);
        while (l < r) {
            const int mid = l+(r-l)/2;
            const int a = tree.ancestor(v,mid);
            const auto [begin,end] = tree.subtree(a);
            if (fenwick.sum(begin,end) >= threshold) r = mid;
            else l = mid+1;
        }
        return tree.ancestor(v,l);
    }
    long long distance(int u,int v) const {
        const auto d = tree.depth(tree.lca(u,v));
        return (tree.depth(u)-d)+static_cast<long long>(tree.depth(v)-d);
    }

public:
    DynamicTreeMedian(std::span<const W> weights,std::span<const std::pair<int,int>> edges,int r = 0)
        : tree(size_checked(weights.size()),edges,r), mass(weights.begin(),weights.end()), fenwick(0), root(r) {
        std::vector<W> ordered(weights.size());
        for (int v = 0; v < tree.size(); ++v) {
            const W w = mass[v];
            if (w > std::numeric_limits<W>::max()-total)
                throw std::overflow_error("total tree median demand");
            total += w;
            ordered[tree.position(v)] = w;
        }
        fenwick = FenwickTree<W>(std::move(ordered));
    }

    int size() const { return tree.size(); }
    W total_demand() const { return total; }
    void set_demand(int v,W weight) {
        const int pos = tree.position(v); // checks v before reading mass[v]
        const W rest = total-mass[v];
        if (weight > std::numeric_limits<W>::max()-rest)
            throw std::overflow_error("total tree median demand");
        // Unsigned subtraction encodes negative deltas; every updated node's
        // actual sum is in [0,total], so the final modular sum is exact.
        fenwick.add(pos,weight-mass[v]);
        mass[v] = weight;
        total = rest+weight;
    }
    std::optional<TreeMedianPath> medians() const {
        if (!tree.size()) return std::nullopt;
        if (!total) return TreeMedianPath{root,root,true};
        const W half = total/2;
        const int w = tree.vertex_at(static_cast<int>(fenwick.lower_bound(half+1)));
        const int hub = lowest(w,half+1);
        if (total&1) return TreeMedianPath{hub,hub,false};

        // A subtree with exactly half the mass intersects at least one of
        // the two middle ranks. The strict hub covers the other endpoint when
        // both ranks happen to lie in the same half-mass branch.
        const int v = tree.vertex_at(static_cast<int>(fenwick.lower_bound(half)));
        const int a = lowest(v,half), b = lowest(w,half);
        TreeMedianPath path{hub,a,false};
        long long far = distance(hub,a);
        if (const auto d = distance(hub,b); d > far) { path = {hub,b,false}; far = d; }
        if (distance(a,b) > far) path = {a,b,false};
        return path;
    }
    bool is_median(int v) const {
        (void)tree.depth(v);
        const auto p = medians();
        return p->all_vertices || distance(p->u,v)+distance(v,p->v) == distance(p->u,p->v);
    }
};

} // namespace eez::daily
