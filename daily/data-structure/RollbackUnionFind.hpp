#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackUnionFind.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class RollbackUnionFind {
    struct Change { int a, b, size_a, size_b; };
    std::vector<int> parent_;
    std::vector<Change> history_;
    int components_;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative rollback DSU size");
        return std::size_t(n);
    }

public:
    explicit RollbackUnionFind(int n) : parent_(checked(n), -1), components_(n) {}
    int leader(int v) const {
        while (parent_.at(v) >= 0) v = parent_[v];
        return v;
    }
    bool same(int a, int b) const { return leader(a) == leader(b); }
    int size(int v) const { return -parent_[leader(v)]; }
    int component_count() const noexcept { return components_; }

    bool merge(int a, int b) {
        a = leader(a); b = leader(b);
        if (a == b) return false;
        if (parent_[a] > parent_[b]) std::swap(a, b);
        history_.push_back({a, b, parent_[a], parent_[b]});
        parent_[a] += parent_[b];
        parent_[b] = a;
        --components_;
        return true;
    }
    std::size_t snapshot() const noexcept { return history_.size(); }
    bool undo() {
        if (history_.empty()) return false;
        const auto [a, b, pa, pb] = history_.back();
        history_.pop_back();
        parent_[a] = pa; parent_[b] = pb;
        ++components_;
        return true;
    }
    void rollback(std::size_t token) {
        if (token > snapshot()) throw std::out_of_range("rollback DSU depth");
        while (snapshot() > token) undo();
    }
};

} // namespace eez::daily
