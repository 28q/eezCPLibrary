#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/LazySegmentTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html
#include "SegmentTree.hpp"
#include <optional>

namespace eez::daily {

// compose(newer, older) applies older first, then newer.
template<class S, class F, class Op, class Mapping, class Compose>
class LazySegmentTree {
    using I = std::size_t;
    I n_, base_;
    S identity_;
    [[no_unique_address]] Op op_;
    [[no_unique_address]] Mapping map_;
    [[no_unique_address]] Compose compose_;
    std::vector<S> tree_;
    std::vector<std::optional<F>> lazy_;

    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }
    void cover(I k, const F& f) {
        tree_[k] = map_(f, tree_[k]);
        if (k < base_) {
            if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);
            else lazy_[k] = f;
        }
    }
    void push(I k) {
        if (!lazy_[k]) return;
        cover(2 * k, *lazy_[k]);
        cover(2 * k + 1, *lazy_[k]);
        lazy_[k].reset();
    }
    void check(I l, I r) const {
        if (l > r || r > n_) throw std::out_of_range("lazy segment tree range");
    }
    void edit(I k, I a, I b, I l, I r, const F& f) {
        if (r <= a || b <= l) return;
        if (l <= a && b <= r) { cover(k, f); return; }
        push(k);
        const I m = a + (b - a) / 2;
        edit(2 * k, a, m, l, r, f);
        edit(2 * k + 1, m, b, l, r, f);
        pull(k);
    }
    S query(I k, I a, I b, I l, I r) {
        if (r <= a || b <= l) return identity_;
        if (l <= a && b <= r) return tree_[k];
        push(k);
        const I m = a + (b - a) / 2;
        S left = query(2 * k, a, m, l, r);
        return op_(left, query(2 * k + 1, m, b, l, r));
    }
    I leaf(I i) {
        for (I k = 1, a = 0, b = base_; k < base_;) {
            push(k);
            const I m = a + (b - a) / 2;
            if (i < m) { k *= 2; b = m; }
            else { k = 2 * k + 1; a = m; }
        }
        return base_ + i;
    }
    template<bool Forward, class Pred>
    std::optional<I> search(I k, I a, I b, I cut, S& acc, const Pred& ok) {
        if constexpr (Forward) { if (b <= cut || a >= n_) return std::nullopt; }
        else { if (a >= cut) return std::nullopt; }
        if ((Forward && cut <= a && b <= n_) || (!Forward && b <= cut)) {
            S next = Forward ? op_(acc, tree_[k]) : op_(tree_[k], acc);
            if (ok(next)) { acc = std::move(next); return std::nullopt; }
            if (b - a == 1) return Forward ? a : b;
        }
        push(k);
        const I m = a + (b - a) / 2;
        if constexpr (Forward) {
            if (auto z = search<true>(2 * k, a, m, cut, acc, ok)) return z;
            return search<true>(2 * k + 1, m, b, cut, acc, ok);
        } else {
            if (auto z = search<false>(2 * k + 1, m, b, cut, acc, ok)) return z;
            return search<false>(2 * k, a, m, cut, acc, ok);
        }
    }

public:
    LazySegmentTree(I n, S identity, Op op, Mapping mapping, Compose compose)
        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),
          op_(std::move(op)), map_(std::move(mapping)), compose_(std::move(compose)),
          tree_(2 * base_, identity_), lazy_(base_) {}
    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping, Compose compose)
        : LazySegmentTree(a.size(), std::move(identity), std::move(op),
                          std::move(mapping), std::move(compose)) {
        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);
        for (I k = base_; --k;) pull(k);
    }
    I size() const noexcept { return n_; }
    S get(I i) {
        if (i >= n_) throw std::out_of_range("lazy segment tree index");
        return tree_[leaf(i)];
    }
    void set(I i, S value) {
        if (i >= n_) throw std::out_of_range("lazy segment tree index");
        I k = leaf(i);
        tree_[k] = std::move(value);
        while (k >>= 1) pull(k);
    }
    void apply(I l, I r, const F& f) { check(l, r); if (l != r) edit(1, 0, base_, l, r, f); }
    void apply(I i, const F& f) {
        if (i >= n_) throw std::out_of_range("lazy segment tree index");
        apply(i, i + 1, f);
    }
    S fold(I l, I r) { check(l, r); return l == r ? identity_ : query(1, 0, base_, l, r); }
    S all_fold() const { return tree_[1]; }
    template<class Pred>
    I max_right(I l, Pred ok) {
        check(l, n_);
        if (!ok(identity_)) throw std::invalid_argument("lazy segment tree predicate");
        S acc = identity_;
        return search<true>(1, 0, base_, l, acc, ok).value_or(n_);
    }
    template<class Pred>
    I min_left(I r, Pred ok) {
        check(0, r);
        if (!ok(identity_)) throw std::invalid_argument("lazy segment tree predicate");
        S acc = identity_;
        return search<false>(1, 0, base_, r, acc, ok).value_or(0);
    }
};


template<class F, class S, class Op, class Mapping, class Compose>
auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping, Compose compose) {
    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a), std::move(identity),
        std::move(op), std::move(mapping), std::move(compose));
}

} // namespace eez::daily
