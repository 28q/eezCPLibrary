#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SegmentTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace segment_tree_detail {
inline std::size_t leaves(std::size_t n) {
    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max() / 2);
    if (n > limit) throw std::length_error("segment tree size");
    return std::bit_ceil(n ? n : std::size_t(1));
}
}

template<class S, class Op>
class SegmentTree {
    using I = std::size_t;
    I n_, base_;
    S identity_;
    [[no_unique_address]] Op op_;
    std::vector<S> tree_;

    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }
    void check(I l, I r) const {
        if (l > r || r > n_) throw std::out_of_range("segment tree range");
    }

public:
    SegmentTree(I n, S identity, Op op)
        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),
          op_(std::move(op)), tree_(2 * base_, identity_) {}
    SegmentTree(std::vector<S> a, S identity, Op op)
        : SegmentTree(a.size(), std::move(identity), std::move(op)) {
        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);
        for (I k = base_; --k;) pull(k);
    }

    I size() const noexcept { return n_; }
    S get(I i) const {
        if (i >= n_) throw std::out_of_range("segment tree index");
        return tree_[base_ + i];
    }
    void set(I i, S value) {
        if (i >= n_) throw std::out_of_range("segment tree index");
        tree_[i += base_] = std::move(value);
        while (i >>= 1) pull(i);
    }
    S fold(I l, I r) const {
        check(l, r);
        S left = identity_, right = identity_;
        for (l += base_, r += base_; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = op_(left, tree_[l++]);
            if (r & 1) right = op_(tree_[--r], right);
        }
        return op_(left, right);
    }
    S all_fold() const { return tree_[1]; }

    // The predicate accepts the identity and is monotone as the range grows.
    template<class Pred>
    I max_right(I l, Pred ok) const {
        check(l, n_);
        if (!ok(identity_)) throw std::invalid_argument("segment tree predicate");
        if (l == n_) return n_;
        S acc = identity_;
        l += base_;
        do {
            while (!(l & 1)) l >>= 1;
            S value = op_(acc, tree_[l]);
            if (!ok(value)) {
                while (l < base_) {
                    l *= 2;
                    value = op_(acc, tree_[l]);
                    if (ok(value)) { acc = std::move(value); ++l; }
                }
                return l - base_;
            }
            acc = std::move(value);
            ++l;
        } while (!std::has_single_bit(l));
        return n_;
    }
    template<class Pred>
    I min_left(I r, Pred ok) const {
        check(0, r);
        if (!ok(identity_)) throw std::invalid_argument("segment tree predicate");
        if (!r) return 0;
        S acc = identity_;
        r += base_;
        do {
            --r;
            while (r > 1 && (r & 1)) r >>= 1;
            S value = op_(tree_[r], acc);
            if (!ok(value)) {
                while (r < base_) {
                    r = 2 * r + 1;
                    value = op_(tree_[r], acc);
                    if (ok(value)) { acc = std::move(value); --r; }
                }
                return r + 1 - base_;
            }
            acc = std::move(value);
        } while (!std::has_single_bit(r));
        return 0;
    }
};

} // namespace eez::daily
