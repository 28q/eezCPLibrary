#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StringSetLCP.hpp
// https://28q.github.io/eezCPLibrary/daily/string/StringSetLCP.hpp.html
#include "../data-structure/RangeExtremumIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// LCP between words in an immutable indexed collection (not suffixes of one word).
class StringSetLCP {
    std::vector<int> order_, rank_;
    std::vector<std::size_t> lengths_;
    RangeExtremumIndex<std::size_t> adjacent_;

    void check(int id) const {
        if (id < 0 || id >= size()) throw std::out_of_range("word ID");
    }

public:
    template<class Words, class Less = std::less<>>
    explicit StringSetLCP(const Words& words, Less less = {}) {
        if (words.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many words");
        const int n = static_cast<int>(words.size());
        order_.resize(n);
        rank_.resize(n);
        lengths_.resize(n);
        std::iota(order_.begin(), order_.end(), 0);
        auto prefix = [&](int a, int b) {
            const auto& s = words[a];
            const auto& t = words[b];
            const std::size_t sn = s.size(), tn = t.size();
            std::size_t k = 0;
            while (k < sn && k < tn && !less(s[k], t[k]) && !less(t[k], s[k])) ++k;
            return k;
        };
        for (int i = 0; i < n; ++i) lengths_[i] = words[i].size();
        std::sort(order_.begin(), order_.end(), [&](int a, int b) {
            const auto k = prefix(a, b);
            if (k == lengths_[a] && k == lengths_[b]) return a < b;
            if (k == lengths_[a] || k == lengths_[b]) return k == lengths_[a];
            return less(words[a][k], words[b][k]);
        });
        std::vector<std::size_t> near;
        for (int r = 0; r < n; ++r) {
            const int id = order_[r];
            rank_[id] = r;
            if (r) near.push_back(prefix(order_[r - 1], id));
        }
        adjacent_ = RangeExtremumIndex<std::size_t>(std::move(near));
    }

    int size() const { return static_cast<int>(order_.size()); }
    const std::vector<int>& order() const { return order_; }
    int rank(int id) const { check(id); return rank_[id]; }
    std::size_t lcp(int a, int b) const {
        check(a);
        check(b);
        if (a == b) return lengths_[a];
        const int x = rank_[a], y = rank_[b];
        return *adjacent_.extremum(std::min(x, y), std::max(x, y));
    }

    std::pair<int, int> prefix_rank_range(int id, std::size_t length) const {
        const int r = rank(id);
        if (length > lengths_[id]) throw std::out_of_range("prefix length");
        if (!length) return {0, size()};
        int lo = 0, hi = r;
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2;
            if (lcp(id, order_[mid]) >= length) hi = mid;
            else lo = mid + 1;
        }
        const int left = lo;
        lo = r;
        hi = size() - 1;
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2 + 1;
            if (lcp(id, order_[mid]) >= length) lo = mid;
            else hi = mid - 1;
        }
        return {left, lo + 1};
    }
};

} // namespace eez::daily
