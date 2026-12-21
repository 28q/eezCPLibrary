#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/substring_occurrences.hpp
// https://28q.github.io/eezCPLibrary/daily/string/substring_occurrences.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
class SubstringOccurrences {
    int n_, bits_;
    std::size_t base_;
    std::vector<int> rank_, min_;
    std::vector<std::vector<int>> zeros_;

    static std::vector<int> suffix_array(std::string_view s) {
        const int n = static_cast<int>(s.size());
        std::vector<int> sa(n), temp(n), rank(n), next(n);
        std::vector<int> freq(std::max(n + 1, 257));
        std::iota(sa.begin(), sa.end(), 0);
        for (int i = 0; i < n; ++i) rank[i] = static_cast<unsigned char>(s[i]) + 1;
        for (int len = 1; len < n;) {
            auto first = [&](int i) { return rank[i]; };
            auto second = [&](int i) { return i < n - len ? rank[i + len] : 0; };
            auto sort_key = [&](auto key) {
                std::fill(freq.begin(), freq.end(), 0);
                for (int i : sa) ++freq[key(i)];
                int sum = 0;
                for (int& f : freq) { int sz = f; f = sum; sum += sz; }
                for (int i : sa) temp[freq[key(i)]++] = i;
                sa.swap(temp);
            };
            sort_key(second);
            sort_key(first);
            int classes = 1;
            next[sa[0]] = 1;
            for (int i = 1; i < n; ++i) {
                int x = sa[i - 1], y = sa[i];
                classes += first(x) != first(y) || second(x) != second(y);
                next[y] = classes;
            }
            rank.swap(next);
            if (classes == n) break;
            len = len > n / 2 ? n : 2 * len;
        }
        return sa;
    }

    // First (or last) index in [ql,qr) with LCP < need.
    int boundary(std::size_t v, std::size_t lo, std::size_t hi,
                 std::size_t ql, std::size_t qr, int need, bool last) const {
        if (qr <= lo || hi <= ql || min_[v] >= need) return -1;
        if (hi - lo == 1) return static_cast<int>(lo);
        const auto mid = (lo + hi) / 2;
        int a = last ? boundary(2*v+1, mid, hi, ql, qr, need, last)
                     : boundary(2*v, lo, mid, ql, qr, need, last);
        if (a != -1) return a;
        return last ? boundary(2*v, lo, mid, ql, qr, need, last)
                    : boundary(2*v+1, mid, hi, ql, qr, need, last);
    }

    int less(int a, int b, int bound) const {
        if (bound >= n_) return b - a;
        int count = 0;
        for (int bit = bits_; bit-- > 0;) {
            const auto& z = zeros_[bit];
            if ((bound >> bit) & 1) {
                count += z[b] - z[a];
                a += z.back() - z[a]; b += z.back() - z[b];
            } else {
                a = z[a]; b = z[b];
            }
        }
        return count;
    }

    int select(int a, int b, int k) const {
        int pos = 0;
        for (int bit = bits_; bit-- > 0;) {
            const auto& z = zeros_[bit];
            const int left = z[b] - z[a];
            if (k >= left) {
                pos |= 1 << bit;
                k -= left;
                a += z.back() - z[a]; b += z.back() - z[b];
            } else {
                a = z[a]; b = z[b];
            }
        }
        return pos;
    }

    void check(int a, int b, int l, int r) const {
        if (a < 0 || b > n_ || a >= b || l < 0 || l > r || r > n_)
            throw std::invalid_argument("expected nonempty pattern and valid half-open ranges");
    }

    std::pair<int, int> interval(int a, int need) const {
        const int p = rank_[a];
        const int x = boundary(1, 0, base_, 1, p + 1, need, true);
        const int y = boundary(1, 0, base_, p + 1, n_, need, false);
        return {std::max(0, x), y == -1 ? n_ : y};
    }

public:
    // O(n log n) construction time/space for n >= 2; constant otherwise. The text is not retained.
    explicit SubstringOccurrences(std::string_view s) {
        if (s.size() >= std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("text too long");
        n_ = static_cast<int>(s.size());
        bits_ = std::bit_width(static_cast<unsigned>(n_ ? n_ - 1 : 0));
        base_ = std::bit_ceil(std::max(std::size_t(1), s.size()));
        if (base_ > min_.max_size() / 2) throw std::length_error("text too long");
        auto sa = suffix_array(s);
        rank_.resize(n_);
        min_.assign(2 * base_, std::numeric_limits<int>::max());
        for (int i = 0; i < n_; ++i) rank_[sa[i]] = i;
        for (int i = 0, h = 0; i < n_; ++i) {
            int p = rank_[i];
            if (!p) { h = 0; continue; }
            int j = sa[p - 1];
            while (h < n_ - std::max(i, j) && s[i+h] == s[j+h]) ++h;
            min_[base_ + p] = h;
            if (h) --h;
        }
        for (auto i = base_; --i > 0;) min_[i] = std::min(min_[2*i], min_[2*i+1]);

        zeros_.resize(bits_);
        std::vector<int> temp(n_);
        for (int bit = bits_; bit-- > 0;) {
            auto& z = zeros_[bit];
            z.resize(n_ + 1);
            for (int i = 0; i < n_; ++i) z[i+1] = z[i] + !((sa[i] >> bit) & 1);
            for (int i = 0; i < n_; ++i) {
                const int to = z[i] != z[i+1] ? z[i] : z.back() + (i - z[i]);
                temp[to] = sa[i];
            }
            sa.swap(temp);
        }
    }

    // Count overlapping occurrences of S[a:b] fully inside S[l:r]. O(log n) for n >= 2; constant otherwise.
    int count(int a, int b, int l, int r) const {
        check(a, b, l, r);
        const int len = b - a;
        if (r - l < len) return 0;
        auto [i, j] = interval(a, len);
        return less(i, j, r - len + 1) - less(i, j, l);
    }

    // Return the k-th starting position in increasing order (zero-indexed).
    // Out-of-range k returns nullopt. O(log n) for n >= 2; constant otherwise.
    std::optional<int> kth(int a, int b, int l, int r, int k) const {
        check(a, b, l, r);
        const int len = b - a;
        if (k < 0 || r - l < len) return std::nullopt;
        auto [i, j] = interval(a, len);
        const int skip = less(i, j, l);
        if (k >= j - i - skip) return std::nullopt;
        const int pos = select(i, j, k + skip);
        if (pos > r - len) return std::nullopt;
        return pos;
    }
};
} // namespace eez::daily
