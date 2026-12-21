#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctSubstringIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class DistinctSubstringIndex {
    SuffixIndex index_;
    std::vector<std::uint64_t> sums_{0};

    int before(int rank) const {
        return rank ? index_.adjacent_lcp()[rank - 1] : 0;
    }
    void build() {
        const auto sa = index_.suffix_array();
        sums_.reserve(sa.size() + 1);
        // Longer prefixes of this suffix appear here for the first time in lexicographic order.
        for (int r = 0; r < size(); ++r)
            sums_.push_back(sums_.back() + (size() - sa[r] - before(r)));
    }

public:
    explicit DistinctSubstringIndex(std::string_view s, bool descending = false)
        : index_(s, descending) { build(); }
    template<std::integral T, std::size_t Extent>
    explicit DistinctSubstringIndex(std::span<T, Extent> s, bool descending = false)
        : index_(s, descending) { build(); }

    int size() const { return index_.size(); }
    std::uint64_t count() const { return sums_.back(); }

    // Returns one [l,r) representing the kth distinct nonempty substring.
    std::optional<std::pair<int, int>> kth(std::uint64_t k) const {
        if (k >= count()) return std::nullopt;
        const int r = static_cast<int>(std::upper_bound(sums_.begin(), sums_.end(), k) - sums_.begin() - 1);
        const int start = index_.suffix_array()[r];
        const auto len = before(r) + 1 + static_cast<int>(k - sums_[r]);
        return std::pair{start, start + len};
    }

    std::uint64_t rank(int l, int r) const {
        if (l < 0 || l >= r || r > size()) throw std::out_of_range("nonempty substring");
        const int len = r - l;
        const auto sa = index_.suffix_array();
        int lo = 0, hi = index_.rank(l);
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2;
            if (index_.lce(sa[mid], l) >= len) hi = mid;
            else lo = mid + 1;
        }
        return sums_[lo] + (len - 1 - before(lo));
    }

    std::vector<std::uint64_t> counts_by_length() const {
        const auto sa = index_.suffix_array();
        std::vector<int> delta(sa.size() + 2);
        for (int r = 0; r < size(); ++r) {
            ++delta[before(r) + 1];
            --delta[size() - sa[r] + 1];
        }
        std::vector<std::uint64_t> counts(sa.size() + 1);
        int sum = 0;
        for (int i = 1; i <= size(); ++i) {
            sum += delta[i];
            counts[i] = static_cast<std::uint64_t>(sum);
        }
        return counts;
    }
};

} // namespace eez::daily
