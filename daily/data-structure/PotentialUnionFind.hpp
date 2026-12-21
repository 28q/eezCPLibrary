#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PotentialUnionFind.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html
#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// An accepted constraint impose(u,v,x) means A_u = A_v * x.
template<class T, class Op, class Inv, class Eq = std::equal_to<T>>
class PotentialUnionFind {
    std::vector<int> parent_;
    std::vector<T> link_; // inverse(A_parent[v]) * A_v
    [[no_unique_address]] Op op_;
    [[no_unique_address]] Inv inv_;
    [[no_unique_address]] Eq eq_;
    int components_;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative potential DSU size");
        return std::size_t(n);
    }

public:
    PotentialUnionFind(int n, T identity, Op op, Inv inverse, Eq equal = {})
        : parent_(checked(n), -1), link_(parent_.size(), identity),
          op_(std::move(op)), inv_(std::move(inverse)), eq_(std::move(equal)), components_(n) {}

    int leader(int v) {
        const int p = parent_.at(v);
        if (p < 0) return v;
        const int root = leader(p);
        link_[v] = op_(link_[p], link_[v]);
        return parent_[v] = root;
    }
    bool same(int u, int v) { return leader(u) == leader(v); }
    int size(int v) { return -parent_[leader(v)]; }
    int component_count() const noexcept { return components_; }

    std::optional<T> relation(int u, int v) {
        if (!same(u, v)) return std::nullopt;
        return op_(inv_(link_[v]), link_[u]);
    }

    // Return false and do not retain the new constraint if it contradicts the old ones.
    bool impose(int u, int v, const T& x) {
        int ru = leader(u), rv = leader(v);
        if (ru == rv) return eq_(link_[u], op_(link_[v], x));
        T shift = op_(op_(link_[v], x), inv_(link_[u]));
        if (parent_[rv] > parent_[ru]) {
            std::swap(ru, rv);
            shift = inv_(shift);
        }
        parent_[rv] += parent_[ru];
        parent_[ru] = rv;
        link_[ru] = std::move(shift);
        --components_;
        return true;
    }
};

} // namespace eez::daily
