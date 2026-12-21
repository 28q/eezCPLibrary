#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/EqualDistanceTreeVertices.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/EqualDistanceTreeVertices.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "TreeDiameter.hpp"
#include "../data-structure/FenwickTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct EquidistantTreeResult { int count; std::uint64_t mass; std::optional<int> midpoint; };

class EqualDistanceTreeVertices {
    using D = std::int64_t;
    using W = std::uint64_t;
    struct Compressed {
        std::vector<int> component, representative;
        std::vector<std::pair<int,int>> edges;
        std::vector<D> lengths;
    };
    static Compressed compress(int n,std::span<const TreeLengthEdge> input) {
        if (n < 0 || input.size() != static_cast<std::size_t>(n ? n-1 : 0))
            throw std::invalid_argument("expected a tree for equidistance");
        UnionFind validate(n), zero(n);
        D sum = 0;
        for (auto [u,v,w] : input) {
            if (u < 0 || u >= n || v < 0 || v >= n)
                throw std::out_of_range("equidistant tree endpoint");
            if (w < 0 || !validate.merge(u,v))
                throw std::invalid_argument("expected a tree with nonnegative lengths");
            if (w > std::numeric_limits<D>::max()-sum) throw std::overflow_error("sum of tree lengths");
            sum += w;
            if (!w) zero.merge(u,v);
        }
        Compressed c;
        std::vector<int> id(n,-1);
        c.component.resize(n);
        for (int v = 0; v < n; ++v) {
            auto& i = id[zero.leader(v)];
            if (i < 0) { i = static_cast<int>(c.representative.size()); c.representative.push_back(v); }
            c.component[v] = i;
        }
        for (auto [u,v,w] : input) if (w) {
            c.edges.emplace_back(c.component[u],c.component[v]); c.lengths.push_back(w);
        }
        return c;
    }

    HeavyLightDecomposition tree;
    std::vector<int> component, representative, count;
    std::vector<D> depth;
    std::vector<W> mass;
    FenwickTree<W> fenwick;
    W total = 0;

    EqualDistanceTreeVertices(Compressed c,std::span<const W> initial)
        : tree(static_cast<int>(c.representative.size()),c.edges),component(std::move(c.component)),
          representative(std::move(c.representative)),count(tree.size()),depth(tree.size()),
          mass(component.size(),1),fenwick(0) {
        if (!initial.empty() && initial.size() != component.size())
            throw std::invalid_argument("equidistant tree mass size");
        if (!initial.empty()) mass.assign(initial.begin(),initial.end());
        std::vector<W> ordered(tree.size());
        std::vector<D> above(tree.size());
        for (std::size_t e = 0; e < c.edges.size(); ++e) {
            const auto [u,v] = c.edges[e];
            above[tree.parent(u) == v ? u : v] = c.lengths[e];
        }
        for (int i = 1; i < tree.size(); ++i) {
            const int v = tree.vertex_at(i);
            depth[v] = depth[tree.parent(v)]+above[v];
        }
        for (std::size_t v = 0; v < mass.size(); ++v) {
            if (mass[v] > std::numeric_limits<W>::max()-total)
                throw std::overflow_error("sum of equidistant tree masses");
            total += mass[v];
            const int a = component[v];
            ++count[a]; ordered[tree.position(a)] += mass[v];
        }
        for (int i = tree.size(); i-- > 1;) {
            const int v = tree.vertex_at(i);
            count[tree.parent(v)] += count[v];
        }
        fenwick = FenwickTree<W>(std::move(ordered));
    }
    std::pair<int,W> side(int center,int toward) const {
        const int next = tree.kth_on_path(center,toward,1);
        const bool down = tree.parent(next) == center;
        const int x = down ? next : center;
        const auto [l,r] = tree.subtree(x);
        const W w = fenwick.sum(l,r);
        return down ? std::pair{count[x],w} :
                      std::pair{static_cast<int>(component.size())-count[x],total-w};
    }

public:
    EqualDistanceTreeVertices(int n,std::span<const TreeLengthEdge> edges,
                              std::span<const W> initial = {})
        : EqualDistanceTreeVertices(compress(n,edges),initial) {}

    void set_mass(int v,W w) {
        const int a = component.at(v);
        const W rest = total-mass[v];
        if (w > std::numeric_limits<W>::max()-rest)
            throw std::overflow_error("sum of equidistant tree masses");
        fenwick.add(tree.position(a),w-mass[v]);
        mass[v] = w; total = rest+w;
    }

    EquidistantTreeResult query(int u,int v) const {
        u = component.at(u); v = component.at(v);
        const int n = static_cast<int>(component.size());
        if (u == v) return {n,total,std::nullopt};
        const int a = tree.lca(u,v);
        const D length = (depth[u]-depth[a])+(depth[v]-depth[a]);
        if (length%2) return {0,0,std::nullopt};
        const D half = length/2;
        const int x = depth[u]-depth[a] >= half ? u : v;
        const D target = depth[x]-half;
        int l = 0,r = tree.depth(x)-tree.depth(a);
        while (l < r) {
            const int mid = l+(r-l)/2;
            if (depth[tree.ancestor(x,mid)] <= target) r = mid;
            else l = mid+1;
        }
        const int m = tree.ancestor(x,l);
        if (depth[m] != target) return {0,0,std::nullopt};
        const auto [c,w] = side(m,u);
        const auto [d,z] = side(m,v);
        return {n-c-d,total-w-z,representative[m]};
    }
};

} // namespace eez::daily
