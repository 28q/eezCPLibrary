#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/BoundedJumpDAGDP.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {
// The multiplication order is prefix value ⊗ edge weight. Addition is
// commutative, multiplication need not be. Zero must annihilate products.
template<class Semiring>
class BoundedJumpDAGDP {
public:
    using value_type = typename Semiring::value_type;

private:
    using T = value_type;
    static_assert(!std::is_same_v<T, bool>, "use an integer or wrapper for Boolean values");
    using Size = std::size_t;
    int n_, w_, block_;
    Size dim_, area_ = 0, base_ = 0;
    Semiring op_;
    T zero_, one_;
    std::vector<T> edges_, seeds_, tree_;

    void vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex index");
    }

    Size edge_index(int u, int v) const {
        vertex(u);
        vertex(v);
        if (u >= v || v - u > w_) throw std::out_of_range("edge outside forward jump bound");
        return Size(v) * w_ + w_ - (v - u);
    }

    T* mat(Size i) { return tree_.data() + i * area_; }
    const T* mat(Size i) const { return tree_.data() + i * area_; }

    void accumulate(T& out, const T& x, const T& y) const {
        if (!(x == zero_) && !(y == zero_)) out = op_.add(out, op_.mul(x, y));
    }

    // Multiply one row by the sparse transition at v, in place.
    void step(T* row, int v) const {
        T value = zero_;
        const T* edge = edges_.data() + Size(v) * w_;
        for (int j = 0; j < w_; ++j) accumulate(value, row[j], edge[j]);
        accumulate(value, row[w_], seeds_[v]);
        for (int j = 1; j < w_; ++j) row[j-1] = std::move(row[j]);
        row[w_-1] = std::move(value);
    }

    void rebuild(Size blk) {
        T* a = mat(base_ + blk);
        std::fill_n(a, area_, zero_);
        for (Size i = 0; i < dim_; ++i) a[i * dim_ + i] = one_;
        if (blk > Size((n_ - 1) / block_)) return;
        const Size first = blk * block_, last = first + std::min(Size(n_) - first, Size(block_));
        for (Size v = first; v < last; ++v)
            for (Size i = 0; i < dim_; ++i) step(a + i * dim_, static_cast<int>(v));
    }

    void pull(Size i) {
        T* a = mat(i);
        const T* l = mat(2*i);
        const T* r = mat(2*i+1);
        std::fill_n(a, area_, zero_);
        for (Size x = 0; x < dim_; ++x)
            for (Size k = 0; k < dim_; ++k) if (!(l[x*dim_+k] == zero_))
                for (Size y = 0; y < dim_; ++y)
                    accumulate(a[x*dim_+y], l[x*dim_+k], r[k*dim_+y]);
    }

    void refresh(int lo, int hi) {
        Size l = Size(lo / block_), r = Size(hi / block_);
        for (Size i = l; i <= r; ++i) rebuild(i);
        for (l = (l + base_) / 2, r = (r + base_) / 2; l; l /= 2, r /= 2)
            for (Size i = l; i <= r; ++i) pull(i);
    }

    void apply(std::vector<T>& row, std::vector<T>& scratch, Size i) const {
        std::fill(scratch.begin(), scratch.end(), zero_);
        const T* a = mat(i);
        for (Size x = 0; x < dim_; ++x) if (!(row[x] == zero_))
            for (Size y = 0; y < dim_; ++y) accumulate(scratch[y], row[x], a[x*dim_+y]);
        row.swap(scratch);
    }

    T interval(std::vector<T>& row, int lo, int hi) const {
        while (lo < hi && lo % block_) step(row.data(), lo++);
        const int end_block = hi / block_;
        std::array<Size, std::numeric_limits<Size>::digits> right;
        Size count = 0;
        std::vector<T> scratch(dim_, zero_);
        for (Size l = base_ + lo / block_, r = base_ + end_block; l < r; l /= 2, r /= 2) {
            if (l & 1) apply(row, scratch, l++);
            if (r & 1) right[count++] = --r;
        }
        while (count) apply(row, scratch, right[--count]);
        lo = std::max(lo, end_block * block_);
        while (lo < hi) step(row.data(), lo++);
        return row[w_-1];
    }

    int clear_out_weights(int u) {
        const int last = u + std::min(w_, n_ - 1 - u);
        for (int v = u + 1; v <= last; ++v)
            edges_[Size(v) * w_ + w_ - (v - u)] = zero_;
        return last;
    }

public:
    BoundedJumpDAGDP(int n, int max_jump, Semiring op, int block_width = 32)
        : BoundedJumpDAGDP(n, max_jump, {}, {}, std::move(op), block_width) {}

    // Incoming row v lists the weights from v-W, ..., v-1, flattened row-major.
    // Entries with negative source are ignored. Empty arrays mean all zeros.
    BoundedJumpDAGDP(int n, int max_jump, std::vector<T> incoming, std::vector<T> seeds,
                     Semiring op, int block_width = 32)
        : n_(n), w_(max_jump), block_(block_width), dim_(0), op_(std::move(op)),
          zero_(op_.zero()), one_(op_.one()) {
        if (n < 0 || w_ <= 0 || block_ <= 0) throw std::invalid_argument("invalid DAG dimensions");
        if (Size(n_) > edges_.max_size() / Size(w_)) throw std::length_error("DAG too large");
        const Size edges = Size(n_) * w_;
        if ((!incoming.empty() && incoming.size() != edges) ||
            (!seeds.empty() && seeds.size() != Size(n_)))
            throw std::invalid_argument("invalid bulk array size");
        if (!n_) return;

        dim_ = Size(w_) + 1;
        const Size blocks = 1 + (n_ - 1) / block_;
        base_ = std::bit_ceil(blocks);
        const Size cap = tree_.max_size();
        if (dim_ > cap / dim_ || base_ > cap / 2 || dim_ * dim_ > cap / (2 * base_))
            throw std::length_error("transition tree too large");
        area_ = dim_ * dim_;
        if (incoming.empty()) incoming.assign(edges, zero_);
        for (int v = 0; v < std::min(n_, w_); ++v)
            std::fill_n(incoming.data() + Size(v)*w_, w_ - v, zero_);
        if (seeds.empty()) seeds.assign(n_, zero_);
        edges_ = std::move(incoming);
        seeds_ = std::move(seeds);

        tree_.assign(2 * base_ * area_, zero_);
        for (Size i = 0; i < base_; ++i) rebuild(i);
        for (Size i = base_; --i > 0;) pull(i);
    }

    void set_edge(int u, int v, T value) {
        edges_[edge_index(u, v)] = std::move(value);
        refresh(v, v);
    }

    void erase_edge(int u, int v) { set_edge(u, v, zero_); }

    void set_seed(int v, T value) {
        vertex(v);
        seeds_[v] = std::move(value);
        refresh(v, v);
    }

    void clear_in(int v) {
        vertex(v);
        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);
        refresh(v, v);
    }

    void clear_out(int u) {
        vertex(u);
        const int last = clear_out_weights(u);
        if (u < last) refresh(u + 1, last);
    }

    void clear_incident(int v) {
        vertex(v);
        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);
        refresh(v, clear_out_weights(v));
    }

    T dp(int v) const {
        vertex(v);
        std::vector<T> row(dim_, zero_);
        row[w_] = one_;
        return interval(row, 0, v + 1);
    }

    T path(int u, int v) const {
        vertex(u);
        vertex(v);
        if (u >= v) return u == v ? one_ : zero_;
        std::vector<T> row(dim_, zero_);
        row[w_-1] = one_;
        return interval(row, u + 1, v + 1);
    }
};
} // namespace eez::fast
