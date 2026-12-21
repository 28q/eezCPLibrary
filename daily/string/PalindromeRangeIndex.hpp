#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRangeIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeIndex.hpp.html
#include "Manacher.hpp"
#include "../data-structure/RangeExtremumIndex.hpp"
#include <cstddef>
#include <functional>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class PalindromeRangeIndex {
    using Max = RangeExtremumIndex<int, std::greater<int>>;
    Max odd_, even_;

    static std::pair<int, int> best(const Max& radius, int l, int r, bool odd) {
        const int length = r - l;
        int lo = 0, hi = length / 2 + (odd && length % 2);
        while (lo < hi) {
            const int k = lo + (hi - lo) / 2 + 1;
            const int a = l + k - odd, b = (r - k) + 1;
            if (*radius.extremum(a, b) >= k) lo = k;
            else hi = k - 1;
        }
        const int k = lo;
        if (!k) return {l, l};
        lo = l + k - odd;
        hi = r - k;
        const int first = lo;
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2;
            if (*radius.extremum(first, mid + 1) >= k) hi = mid;
            else lo = mid + 1;
        }
        return {lo - k + odd, lo + k};
    }

    void check(int l, int r) const {
        if (l < 0 || l > r || r > size()) throw std::out_of_range("palindrome range");
    }

public:
    template<class Seq>
    explicit PalindromeRangeIndex(const Seq& s) {
        if (std::size_t(s.size()) > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("palindrome index too large");
        const Manacher m(s);
        odd_ = Max(std::vector<int>(m.odd().begin(), m.odd().end()));
        even_ = Max(std::vector<int>(m.even().begin(), m.even().end()));
    }

    int size() const { return odd_.size(); }
    std::pair<int, int> longest_odd(int l, int r) const { check(l, r); return best(odd_, l, r, true); }
    std::pair<int, int> longest_even(int l, int r) const { check(l, r); return best(even_, l, r, false); }
    std::pair<int, int> longest(int l, int r) const {
        const auto a = longest_odd(l, r), b = longest_even(l, r);
        return a.second - a.first >= b.second - b.first ? a : b;
    }
};

} // namespace eez::daily
