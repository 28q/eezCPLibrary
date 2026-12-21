#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/UniqueSubstringIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/UniqueSubstringIndex.hpp.html
#include "SuffixIndex.hpp"
#include "../data-structure/RangeExtremumIndex.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class UniqueSubstringIndex {
    int n_;
    std::vector<int> ends_;
    RangeExtremumIndex<int> shortest_;

    explicit UniqueSubstringIndex(const SuffixIndex& index) : n_(index.size()) {
        const auto adj = index.adjacent_lcp();
        std::vector<int> lengths;
        for (int i = 0; i < n_; ++i) {
            const auto r = index.rank(i);
            const auto len = 1 + std::max(r ? adj[r - 1] : 0, r + 1 < n_ ? adj[r] : 0);
            if (len > n_ - i) break;
            ends_.push_back(i + len);
            lengths.push_back(len);
        }
        shortest_ = RangeExtremumIndex<int>(std::move(lengths));
    }

public:
    explicit UniqueSubstringIndex(std::string_view s) : UniqueSubstringIndex(SuffixIndex(s)) {}
    template<std::integral T, std::size_t Extent>
    explicit UniqueSubstringIndex(std::span<T, Extent> s) : UniqueSubstringIndex(SuffixIndex(s)) {}

    int size() const { return n_; }

    std::optional<int> shortest_length_at(int i) const {
        if (i < 0 || i >= n_) throw std::out_of_range("substring position");
        if (i >= static_cast<int>(ends_.size())) return std::nullopt;
        return ends_[i] - i;
    }

    std::pair<int, int> shortest_cover(int l, int r) const {
        if (l < 0 || l >= r || r > n_) throw std::out_of_range("nonempty cover interval");
        const int size = std::min(l + 1, static_cast<int>(ends_.size()));
        // Earliest unique endpoints are nondecreasing with the start.
        const int split = static_cast<int>(std::upper_bound(ends_.begin(), ends_.begin() + size, r) - ends_.begin());
        std::pair<int, int> best{0, n_};
        if (split) best = {split - 1, r};
        if (const auto j = shortest_.arg_extremum(split, size)) {
            const int len = ends_[*j] - *j, current = best.second - best.first;
            if (len < current || (len == current && *j < best.first)) best = {*j, ends_[*j]};
        }
        return best;
    }
};

} // namespace eez::daily
