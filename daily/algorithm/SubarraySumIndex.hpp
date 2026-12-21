#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumIndex.hpp.html
#include "detail/SignedPrefixSum.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class SubarraySumIndex {
    using I = std::int64_t;
    using U = std::uint64_t;
    std::vector<I> prefix_, sorted_;
    std::vector<std::size_t> ranks_;
    I min_ = std::numeric_limits<I>::max(), max_ = std::numeric_limits<I>::min();

public:
    explicit SubarraySumIndex(std::span<const I> a) {
        // This bound ensures both all frequency counters and the result fit.
        if (a.size() > std::numeric_limits<std::int32_t>::max())
            throw std::length_error("subarray sum index");
        prefix_ = signed_prefix_detail::prefix(a);
        I small = 0, large = 0;
        for (std::size_t i = 1; i < prefix_.size(); ++i) {
            I x = prefix_[i];
            min_ = std::min(min_, signed_prefix_detail::checked_difference(x, large));
            max_ = std::max(max_, signed_prefix_detail::checked_difference(x, small));
            small = std::min(small, x);
            large = std::max(large, x);
        }
        sorted_ = prefix_;
        std::sort(sorted_.begin(), sorted_.end());
        sorted_.erase(std::unique(sorted_.begin(), sorted_.end()), sorted_.end());
        for (I x : prefix_) ranks_.push_back(static_cast<std::size_t>(
            std::lower_bound(sorted_.begin(), sorted_.end(), x) - sorted_.begin()));
    }
    U size() const noexcept {
        const U n = prefix_.size() - 1;
        return n*(n+1)/2;
    }
    U count_at_most(I k) const {
        if (k < min_) return 0;
        if (k >= max_) return size();
        FenwickTree<std::int32_t> fw(sorted_.size());
        U ans = 0;
        for (std::size_t i = 0; i < prefix_.size(); ++i) {
            const auto pos = std::partition_point(sorted_.begin(), sorted_.end(), [&](I p) {
                return signed_prefix_detail::difference_greater(prefix_[i], p, k);
            }) - sorted_.begin();
            ans += i - static_cast<std::size_t>(fw.prefix_sum(static_cast<std::size_t>(pos)));
            // At most N entries are ever inserted (even when N=INT32_MAX).
            if (i + 1 < prefix_.size()) fw.add(ranks_[i], 1);
        }
        return ans;
    }
    U count_between(I low, I high) const {
        if (high < low) return 0;
        return count_at_most(high) -
            (low == std::numeric_limits<I>::min() ? 0 : count_at_most(low-1));
    }
    // Zero-based, with multiplicity, over all nonempty subarrays.
    std::optional<I> kth(U k) const {
        if (k >= size()) return std::nullopt;
        auto a = min_, b = max_;
        while (a < b) {
            auto m = std::midpoint(a,b);
            if (count_at_most(m) > k) b = m;
            else a = m + 1;
        }
        return a;
    }
};

} // namespace eez::daily
