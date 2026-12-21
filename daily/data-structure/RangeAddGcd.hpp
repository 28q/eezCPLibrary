#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeAddGcd.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddGcd.hpp.html
#include "FenwickTree.hpp"
#include "SegmentTree.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Updated array elements (not their differences) must stay in signed 64-bit range.
class RangeAddGcd {
    using S = std::size_t;
    using V = std::int64_t;
    using U = std::uint64_t;
    struct Gcd { U operator()(U x, U y) const { return std::gcd(x, y); } };
    FenwickTree<U> delta_;
    SegmentTree<U, Gcd> magnitudes_;
    static constexpr U half = U(1) << 63;
    static U key(V x) { return U(x) ^ half; }
    static U magnitude(V x) { return x < 0 ? U(0) - U(x) : U(x); }
    static U gap(U a, U b) { return a < b ? b - a : a - b; }
    static std::vector<U> deltas(const std::vector<V>& a, bool abs) {
        std::vector<U> v(a.size());
        for (S i = 0; i < a.size(); ++i) {
            U x = key(a[i]), y = i ? key(a[i - 1]) : 0;
            v[i] = abs ? (i ? gap(x, y) : 0) : x - y;
        }
        return v;
    }
    void endpoint(S i, U x) {
        if (i == size()) return;
        delta_.add(i, x);
    }

public:
    explicit RangeAddGcd(const std::vector<V>& a)
        : delta_(deltas(a, false)), magnitudes_(deltas(a, true), U(0), Gcd{}) {}
    S size() const { return delta_.size(); }
    V get(S i) const {
        if (i >= size()) throw std::out_of_range("RangeAddGcd point");
        U x = delta_.prefix_sum(i + 1);
        if (x >= half) return static_cast<V>(x - half);
        return std::numeric_limits<V>::min() + static_cast<V>(x);
    }
    void add(S l, S r, V value) {
        if (l > r || r > size()) throw std::out_of_range("RangeAddGcd range");
        if (l == r) return;
        endpoint(l, U(value));
        endpoint(r, U(0) - U(value));
        if (l) magnitudes_.set(l, gap(delta_.prefix_sum(l), delta_.prefix_sum(l + 1)));
        if (r < size()) magnitudes_.set(r, gap(delta_.prefix_sum(r), delta_.prefix_sum(r + 1)));
    }
    U gcd(S l, S r) const {
        if (l > r || r > size()) throw std::out_of_range("RangeAddGcd range");
        return l == r ? U(0) : std::gcd(magnitude(get(l)), magnitudes_.fold(l + 1, r));
    }
};

} // namespace eez::daily
