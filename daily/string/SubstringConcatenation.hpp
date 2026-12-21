#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubstringConcatenation.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SubstringConcatenation.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace eez::daily {

class SubstringConcatenation {
    SuffixIndex index_;
public:
    using Interval = std::pair<int, int>;
    struct Result { std::size_t lcp; int order; };

    explicit SubstringConcatenation(std::string_view s, bool descending = false)
        : index_(s, descending) {}
    template<std::integral T, std::size_t E>
    explicit SubstringConcatenation(std::span<T, E> s, bool descending = false)
        : index_(s, descending) {}

    Result compare(std::span<const Interval> a, std::span<const Interval> b) const {
        const auto check = [&](std::span<const Interval> xs) {
            std::size_t total = 0;
            for (const auto& [l, r] : xs) {
                if (l < 0 || r < l || r > index_.size())
                    throw std::out_of_range("invalid concatenation interval");
                if (std::size_t(r - l) > std::numeric_limits<std::size_t>::max() - total)
                    throw std::length_error("virtual concatenation too long");
                total += r - l;
            }
        };
        check(a); check(b);
        std::size_t i = 0, j = 0, lcp = 0;
        int x = 0, y = 0;
        while (true) {
            while (i < a.size() && x == a[i].second - a[i].first) { ++i; x = 0; }
            while (j < b.size() && y == b[j].second - b[j].first) { ++j; y = 0; }
            if (i == a.size() || j == b.size())
                return {lcp, (i != a.size()) - (j != b.size())};
            const auto [l, r] = a[i];
            const auto [s, t] = b[j];
            const int cap = std::min(r - l - x, t - s - y);
            const int len = std::min(cap, index_.lce(l + x, s + y));
            lcp += len;
            if (len != cap)
                return {lcp, index_.rank(l + x) < index_.rank(s + y) ? -1 : 1};
            x += len;
            y += len;
        }
    }
};

} // namespace eez::daily
