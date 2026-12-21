#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixCoverIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixCoverIndex.hpp.html
#include "ZAlgorithm.hpp"
#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

namespace eez::daily {

// A cover is a prefix whose complete occurrences cover the whole text.
class PrefixCoverIndex {
    std::vector<std::size_t> z_, lengths_;
public:
    template<class Seq>
    explicit PrefixCoverIndex(const Seq& s) : z_(z_algorithm(s)) {
        const auto n = z_.size();
        if (!n) { lengths_.push_back(0); return; }
        std::vector<std::size_t> first(n, n), link(n, n), prev(n + 1), next(n);
        for (std::size_t i = 1; i < n; ++i) {
            link[i] = first[z_[i]];
            first[z_[i]] = i;
            prev[i] = i - 1;
        }
        prev[n] = n - 1;
        for (std::size_t i = 0; i < n; ++i) next[i] = i + 1;
        std::size_t largest = 1;
        for (std::size_t k = 1; k <= n; ++k) {
            for (std::size_t i = first[k - 1]; i < n; i = link[i]) {
                const auto l = prev[i], r = next[i];
                largest = std::max(largest, r - l);
                next[l] = r;
                prev[r] = l;
            }
            if (largest <= k) lengths_.push_back(k);
        }
    }
    std::span<const std::size_t> cover_lengths() const { return lengths_; }
    std::size_t shortest_cover() const { return lengths_.front(); }
    bool is_cover(std::size_t length) const {
        return std::binary_search(lengths_.begin(), lengths_.end(), length);
    }
    std::vector<std::size_t> occurrences(std::size_t length) const {
        std::vector<std::size_t> out;
        for (std::size_t i = 0; i < z_.size(); ++i)
            if (z_[i] >= length) out.push_back(i);
        if (!length) out.push_back(z_.size());
        return out;
    }
};

} // namespace eez::daily
