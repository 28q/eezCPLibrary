#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DualSegmentTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html
#include "SegmentTree.hpp"
#include <optional>

namespace eez::daily {

// Range actions without an aggregate; compose(newer, older) means newer after older.
template<class S, class F, class Mapping, class Compose>
class DualSegmentTree {
    using I = std::size_t;
    I base_;
    std::vector<S> values_;
    [[no_unique_address]] Mapping map_;
    [[no_unique_address]] Compose compose_;
    std::vector<std::optional<F>> tags_;

    void cover(I k, const F& f) {
        if (tags_[k]) tags_[k] = compose_(f, *tags_[k]);
        else tags_[k] = f;
    }
    void push(I k) {
        if (!tags_[k]) return;
        cover(2 * k, *tags_[k]);
        cover(2 * k + 1, *tags_[k]);
        tags_[k].reset();
    }
    void edit(I k, I a, I b, I l, I r, const F& f) {
        if (r <= a || b <= l) return;
        if (l <= a && b <= r) { cover(k, f); return; }
        push(k);
        const I m = a + (b - a) / 2;
        edit(2 * k, a, m, l, r, f);
        edit(2 * k + 1, m, b, l, r, f);
    }

public:
    DualSegmentTree(std::vector<S> a, Mapping mapping, Compose compose)
        : base_(segment_tree_detail::leaves(a.size())), values_(std::move(a)),
          map_(std::move(mapping)), compose_(std::move(compose)), tags_(2 * base_) {}

    I size() const noexcept { return values_.size(); }
    void apply(I l, I r, const F& f) {
        if (l > r || r > size()) throw std::out_of_range("dual segment tree range");
        if (l != r) edit(1, 0, base_, l, r, f);
    }
    S get(I i) const {
        if (i >= size()) throw std::out_of_range("dual segment tree index");
        S value = values_[i];
        for (I k = base_ + i; k; k >>= 1)
            if (tags_[k]) value = map_(*tags_[k], value);
        return value;
    }
    void set(I i, S value) {
        if (i >= size()) throw std::out_of_range("dual segment tree index");
        const I k = base_ + i;
        for (auto depth = std::bit_width(base_) - 1; depth; --depth) push(k >> depth);
        tags_[k].reset();
        values_[i] = std::move(value);
    }
};


template<class F, class S, class Mapping, class Compose>
auto make_dual_segment_tree(std::vector<S> a, Mapping mapping, Compose compose) {
    return DualSegmentTree<S, F, Mapping, Compose>(std::move(a), std::move(mapping), std::move(compose));
}

} // namespace eez::daily
