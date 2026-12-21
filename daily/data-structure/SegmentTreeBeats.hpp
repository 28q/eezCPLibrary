#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SegmentTreeBeats.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTreeBeats.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// All signed arithmetic intermediates, including lazy propagation, must fit long long.
class SegmentTreeBeats {
    using V = long long;
    using S = std::size_t;
    struct Node {
        V sum = 0, lo = 0, hi = 0, lazy = 0;
        std::optional<V> lo2, hi2;
        S nlo = 0, nhi = 0;
    };
    S n_;
    std::vector<Node> t_;
    static std::optional<V> next_min(std::optional<V> a, std::optional<V> b) {
        return !a ? b : !b ? a : std::optional<V>(std::min(*a, *b));
    }
    static std::optional<V> next_max(std::optional<V> a, std::optional<V> b) {
        return !a ? b : !b ? a : std::optional<V>(std::max(*a, *b));
    }
    void pull(S p) {
        const auto& a = t_[p * 2];
        const auto& b = t_[p * 2 + 1];
        auto& c = t_[p];
        c.sum = a.sum + b.sum;
        c.lo = std::min(a.lo, b.lo);
        c.hi = std::max(a.hi, b.hi);
        c.nlo = (a.lo == c.lo ? a.nlo : 0) + (b.lo == c.lo ? b.nlo : 0);
        c.nhi = (a.hi == c.hi ? a.nhi : 0) + (b.hi == c.hi ? b.nhi : 0);
        c.lo2 = next_min(a.lo == c.lo ? a.lo2 : std::optional<V>(a.lo),
                         b.lo == c.lo ? b.lo2 : std::optional<V>(b.lo));
        c.hi2 = next_max(a.hi == c.hi ? a.hi2 : std::optional<V>(a.hi),
                         b.hi == c.hi ? b.hi2 : std::optional<V>(b.hi));
    }
    void build(S p, S l, S r, const std::vector<V>& a) {
        if (r - l == 1) {
            auto& b = t_[p];
            b.sum = b.lo = b.hi = a[l];
            b.nlo = b.nhi = 1;
        } else {
            S m = l + (r - l) / 2;
            build(p * 2, l, m, a);
            build(p * 2 + 1, m, r, a);
            pull(p);
        }
    }
    void add_node(S p, S n, V x) {
        auto& b = t_[p];
        b.sum += static_cast<V>(n) * x;
        b.lo += x; b.hi += x;
        if (b.lo2) *b.lo2 += x;
        if (b.hi2) *b.hi2 += x;
        if (n > 1) b.lazy += x;
    }
    void cap_node(S p, V x) {
        auto& b = t_[p];
        if (b.hi <= x) return;
        b.sum += (x - b.hi) * static_cast<V>(b.nhi);
        if (b.lo == b.hi) b.lo = x;
        else if (b.lo2 && *b.lo2 == b.hi) b.lo2 = x;
        b.hi = x;
    }
    void floor_node(S p, V x) {
        auto& b = t_[p];
        if (x <= b.lo) return;
        b.sum += (x - b.lo) * static_cast<V>(b.nlo);
        if (b.hi == b.lo) b.hi = x;
        else if (b.hi2 && *b.hi2 == b.lo) b.hi2 = x;
        b.lo = x;
    }
    void push(S p, S l, S m, S r) {
        auto& b = t_[p];
        if (b.lazy) {
            add_node(p * 2, m - l, b.lazy);
            add_node(p * 2 + 1, r - m, b.lazy);
            b.lazy = 0;
        }
        cap_node(p * 2, b.hi); cap_node(p * 2 + 1, b.hi);
        floor_node(p * 2, b.lo); floor_node(p * 2 + 1, b.lo);
    }
    enum class Op { add, chmin, chmax };
    void update(S p, S l, S r, S a, S b, V x, Op op) {
        if (r <= a || b <= l) return;
        const auto& u = t_[p];
        if (op == Op::chmin && u.hi <= x) return;
        if (op == Op::chmax && x <= u.lo) return;
        if (a <= l && r <= b) {
            if (op == Op::add) return add_node(p, r - l, x);
            if (op == Op::chmin && (!u.hi2 || *u.hi2 < x)) return cap_node(p, x);
            if (op == Op::chmax && (!u.lo2 || x < *u.lo2)) return floor_node(p, x);
        }
        S m = l + (r - l) / 2;
        push(p, l, m, r);
        update(p * 2, l, m, a, b, x, op);
        update(p * 2 + 1, m, r, a, b, x, op);
        pull(p);
    }

public:
    struct Summary { V sum = 0; std::optional<V> min, max; };

private:
    Summary query(S p, S l, S r, S a, S b) {
        if (r <= a || b <= l) return {};
        if (a <= l && r <= b) return {t_[p].sum, t_[p].lo, t_[p].hi};
        S m = l + (r - l) / 2;
        push(p, l, m, r);
        auto x = query(p * 2, l, m, a, b), y = query(p * 2 + 1, m, r, a, b);
        return {x.sum + y.sum, next_min(x.min, y.min), next_max(x.max, y.max)};
    }
    void check(S l, S r) const { if (l > r || r > n_) throw std::out_of_range("SegmentTreeBeats range"); }
    void apply(S l, S r, V x, Op op) {
        check(l, r);
        if (l < r) update(1, 0, n_, l, r, x, op);
    }

public:
    explicit SegmentTreeBeats(const std::vector<V>& a) : n_(a.size()) {
        if (n_ > t_.max_size() / 4 || n_ > static_cast<S>(std::numeric_limits<V>::max()))
            throw std::length_error("SegmentTreeBeats size");
        t_.resize(4 * n_);
        if (n_) build(1, 0, n_, a);
    }
    S size() const { return n_; }
    void add(S l, S r, V x) { apply(l, r, x, Op::add); }
    void chmin(S l, S r, V x) { apply(l, r, x, Op::chmin); }
    void chmax(S l, S r, V x) { apply(l, r, x, Op::chmax); }
    Summary fold(S l, S r) {
        check(l, r);
        return l < r ? query(1, 0, n_, l, r) : Summary{};
    }
};

} // namespace eez::daily
