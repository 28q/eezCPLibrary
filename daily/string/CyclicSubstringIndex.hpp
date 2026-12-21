#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CyclicSubstringIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/CyclicSubstringIndex.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class CyclicSubstringIndex {
    std::string s_;
    std::vector<int> order_, classes_;
    // Compare a length-n rotation to the first |p| bytes of the pattern.
    int compare_prefix(int i, std::string_view p) const {
        std::size_t j = static_cast<std::size_t>(i);
        for (unsigned char c : p) {
            const auto v = static_cast<unsigned char>(s_[j]);
            if (c != v) return v < c ? -1 : 1;
            if (++j == s_.size()) j = 0;
        }
        return 0;
    }
public:
    explicit CyclicSubstringIndex(std::string_view s) {
        if (s.size() > std::size_t((std::numeric_limits<int>::max() - 1) / 2))
            throw std::length_error("cyclic substring index too large");
        s_ = s;
        const int n = int(s.size());
        if (!n) return;
        std::string doubled(s);
        doubled.append(s);
        const SuffixIndex suffix(doubled);
        order_.reserve(n);
        classes_.resize(n);
        for (int p : suffix.suffix_array()) if (p < n) order_.push_back(p);
        for (int l = 0, cls = 0; l < n; ++cls) {
            int r = l + 1;
            while (r < n && suffix.lce(order_[l], order_[r]) >= n) ++r;
            for (int i = l; i < r; ++i) classes_[order_[i]] = cls;
            std::sort(order_.begin() + l, order_.begin() + r);
            l = r;
        }
    }
    std::size_t size() const { return s_.size(); }
    std::span<const int> rotation_order() const { return order_; }
    int compare_rotations(int i, int j) const {
        const int a = classes_.at(i), b = classes_.at(j);
        return (a > b) - (a < b);
    }
    std::pair<std::size_t, std::size_t> interval(std::string_view p) const {
        const std::size_t n = size();
        if (!n) return {0, 0};
        for (std::size_t i = n; i < p.size(); ++i)
            if (p[i] != p[i - n]) return {0, 0};
        p = p.substr(0, n);
        const auto l = std::lower_bound(order_.begin(), order_.end(), p,
            [&](int i, std::string_view q) { return compare_prefix(i, q) < 0; });
        const auto r = std::upper_bound(l, order_.end(), p,
            [&](std::string_view q, int i) { return compare_prefix(i, q) > 0; });
        return {static_cast<std::size_t>(l - order_.begin()), static_cast<std::size_t>(r - order_.begin())};
    }
    std::span<const int> occurrences(std::string_view p) const {
        const auto [l, r] = interval(p);
        return rotation_order().subspan(l, r - l);
    }
};

} // namespace eez::daily
