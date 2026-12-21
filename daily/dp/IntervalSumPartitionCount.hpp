#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/IntervalSumPartitionCount.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/IntervalSumPartitionCount.hpp.html
#include "../algorithm/detail/SignedPrefixSum.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::daily {

// Number of partitions into exactly groups nonempty ranges with sums in [low, high].
template<class Count>
Count interval_sum_partition_count(std::span<const std::int64_t> a, std::size_t groups,
                                   std::int64_t low, std::int64_t high, Count one) {
    using I = std::int64_t;
    if (!groups) return a.empty() ? one : Count{};
    const auto n = a.size();
    if (groups > n || high < low) return Count{};
    const auto prefix = signed_prefix_detail::prefix(a);
    auto sorted = prefix;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    std::vector<std::size_t> ranks, left, right;
    for (I s : prefix) {
        ranks.push_back(std::lower_bound(sorted.begin(), sorted.end(), s) - sorted.begin());
        left.push_back(std::partition_point(sorted.begin(), sorted.end(), [&](I p) {
            return signed_prefix_detail::difference_greater(s, p, high);
        }) - sorted.begin());
        right.push_back(std::partition_point(sorted.begin(), sorted.end(), [&](I p) {
            return !signed_prefix_detail::difference_less(s, p, low);
        }) - sorted.begin());
    }
    std::vector<Count> old(n+1), next(n+1);
    old[0] = one;
    for (std::size_t g = 0; g < groups; ++g) {
        FenwickTree<Count> fw(sorted.size());
        for (std::size_t i = 1; i <= n; ++i) {
            fw.add(ranks[i-1], old[i-1]);
            next[i] = fw.sum(left[i], right[i]);
        }
        old.swap(next);
        next[0] = Count{};
    }
    return old[n];
}

} // namespace eez::daily
