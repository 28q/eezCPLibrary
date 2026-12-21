#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseSegmentTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseSegmentTree.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Op>
class SparseSegmentTree {
    using S = std::size_t;
    using X = std::int64_t;
    struct Node { T value; S left = 0, right = 0; };
    static constexpr X lo = std::numeric_limits<X>::min(), hi = std::numeric_limits<X>::max();
    [[no_unique_address]] Op op_;
    std::vector<Node> nodes_;
    std::vector<S> free_;
    S root_ = 0, live_ = 0;

    S make(T value) {
        ++live_;
        if (free_.empty()) {
            nodes_.push_back({std::move(value)});
            return nodes_.size() - 1;
        }
        S p = free_.back();
        free_.pop_back();
        nodes_[p] = Node{std::move(value)};
        return p;
    }
    void drop(S p) {
        free_.push_back(p);
        nodes_[p] = Node{nodes_[0].value};
        --live_;
    }
    S update(S p, X l, X r, X x, const T* value) {
        if (!p && !value) return 0;
        if (l == r) {
            if (value) {
                if (!p) return make(*value);
                nodes_[p].value = *value;
                return p;
            }
            drop(p);
            return 0;
        }
        S a = nodes_[p].left, b = nodes_[p].right;
        const X m = std::midpoint(l, r);
        if (x <= m) a = update(a, l, m, x, value);
        else b = update(b, m + 1, r, x, value);
        if (!a && !b) { if (p) drop(p); return 0; }
        T total = op_(nodes_[a].value, nodes_[b].value);
        if (!p) p = make(std::move(total));
        else nodes_[p].value = std::move(total);
        nodes_[p].left = a; nodes_[p].right = b;
        return p;
    }
    T query(S p, X l, X r, X a, X b) const {
        if (!p || r < a || b < l) return nodes_[0].value;
        if (a <= l && r <= b) return nodes_[p].value;
        const X m = std::midpoint(l, r);
        return op_(query(nodes_[p].left, l, m, a, b), query(nodes_[p].right, m + 1, r, a, b));
    }

public:
    explicit SparseSegmentTree(T identity, Op op) : op_(std::move(op)), nodes_{{std::move(identity)}} {}
    void set(X x, const T& value) { root_ = update(root_, lo, hi, x, &value); }
    void erase(X x) { root_ = update(root_, lo, hi, x, nullptr); }
    T get(X x) const { return fold_closed(x, x); }
    T fold_closed(X a, X b) const {
        if (a > b) throw std::out_of_range("SparseSegmentTree closed range");
        return query(root_, lo, hi, a, b);
    }
    T fold(X a, X b) const {
        if (a > b) throw std::out_of_range("SparseSegmentTree range");
        if (a == b) return nodes_[0].value;
        return fold_closed(a, b - 1);
    }
    T all_fold() const { return nodes_[root_].value; }
    S live_nodes() const { return live_; }
};

} // namespace eez::daily
