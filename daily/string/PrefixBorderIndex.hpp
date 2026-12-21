#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixBorderIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixBorderIndex.hpp.html
#include "PrefixFunction.hpp"
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class PrefixBorderIndex {
    std::vector<std::vector<std::size_t>> up_;
    std::vector<std::size_t> depth_, occurrences_;
    void check(std::size_t n) const {
        if (n >= depth_.size()) throw std::out_of_range("prefix length outside text");
    }
    std::size_t climb(std::size_t n, std::size_t k) const {
        for (unsigned bit = 0; k; k >>= 1, ++bit)
            if (k & 1) n = up_[bit][n];
        return n;
    }
public:
    template<class Sequence>
    explicit PrefixBorderIndex(const Sequence& s) {
        const std::size_t n = s.size();
        if (n == std::numeric_limits<std::size_t>::max()) throw std::length_error("prefix index too large");
        const auto pi = prefix_function(s);
        depth_.assign(n + 1, 0);
        occurrences_.assign(n + 1, 1);
        std::vector<std::size_t> par(n + 1);
        for (std::size_t i = 1; i <= n; ++i) {
            par[i] = pi[i - 1];
            depth_[i] = depth_[par[i]] + 1;
        }
        for (std::size_t i = n; i > 0; --i) occurrences_[par[i]] += occurrences_[i];
        up_.push_back(std::move(par));
        for (int b = 1; b < std::bit_width(n); ++b) {
            const auto& prev = up_.back();
            std::vector<std::size_t> next(n + 1);
            for (std::size_t i = 0; i <= n; ++i) next[i] = prev[prev[i]];
            up_.push_back(std::move(next));
        }
    }
    std::size_t proper_border(std::size_t n) const { check(n); return up_[0][n]; }
    // The trivial full and empty borders are both included (one for empty text).
    std::size_t border_count(std::size_t n) const { check(n); return depth_[n] + 1; }
    std::size_t kth_border(std::size_t n, std::size_t k) const {
        check(n);
        if (k > depth_[n]) throw std::out_of_range("border rank outside prefix");
        return climb(n, k);
    }
    std::size_t occurrences(std::size_t n) const { check(n); return occurrences_[n]; }
    std::size_t common_border(std::size_t n, std::size_t m) const {
        check(n); check(m);
        if (depth_[n] < depth_[m]) std::swap(n, m);
        n = climb(n, depth_[n] - depth_[m]);
        if (n == m) return n;
        for (std::size_t k = up_.size(); k > 0; --k)
            if (up_[k - 1][n] != up_[k - 1][m]) {
                n = up_[k - 1][n];
                m = up_[k - 1][m];
            }
        return up_[0][n];
    }
};

} // namespace eez::daily
