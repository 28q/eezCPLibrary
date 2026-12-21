#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BoundedLengthMaxSubarray.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/BoundedLengthMaxSubarray.hpp.html
#include "../algorithm/detail/SignedPrefixSum.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>

namespace eez::daily {

struct BoundedLengthSubarray {
    std::int64_t sum;
    std::size_t left, right;
};
inline std::optional<BoundedLengthSubarray> bounded_length_max_subarray(
    std::span<const std::int64_t> a, std::size_t min_length, std::size_t max_length) {
    if (!min_length || max_length < min_length)
        throw std::invalid_argument("subarray length");
    if (a.size() < min_length) return std::nullopt;
    const auto prefix = signed_prefix_detail::prefix(a);
    std::deque<std::size_t> min_queue;
    std::optional<BoundedLengthSubarray> ans;
    for (std::size_t r = min_length; r <= a.size(); ++r) {
        const auto l = r - min_length;
        while (!min_queue.empty() && prefix[min_queue.back()] > prefix[l]) min_queue.pop_back();
        min_queue.push_back(l);
        if (r > max_length)
            while (min_queue.front() < r - max_length) min_queue.pop_front();
        const auto i = min_queue.front();
        // If the best candidate is below INT64_MIN, all candidates for this r are
        // below it and can be skipped; an overflow above INT64_MAX is already optimal.
        if (signed_prefix_detail::difference_less(prefix[r], prefix[i], signed_prefix_detail::lo))
            continue;
        const auto x = signed_prefix_detail::checked_difference(prefix[r], prefix[i]);
        if (!ans || x > ans->sum || (x == ans->sum && std::tie(i,r) < std::tie(ans->left,ans->right)))
            ans = BoundedLengthSubarray{x,i,r};
    }
    if (!ans) throw std::overflow_error("maximum subarray sum below int64 minimum");
    return ans;
}

} // namespace eez::daily
