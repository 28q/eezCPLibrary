#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MonotoneSubsequenceOpt.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MonotoneSubsequenceOpt.hpp.html
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class Count>
struct MonotoneSubsequenceResult {
    long long score;
    Count count;
    std::vector<std::size_t> indices;
};

// Nonempty subsequences only; equal scores count all distinct index sets.
template<class T, class Count, class Compare = std::less<>>
std::optional<MonotoneSubsequenceResult<Count>> monotone_subsequence_opt(
    std::span<const T> keys, std::span<const long long> weights, Count one,
    bool strict = true, Compare less = {}) {
    const std::size_t n = keys.size();
    if (n != weights.size()) throw std::invalid_argument("key and weight sizes differ");
    if (!n) return std::nullopt;
    std::vector<T> values(keys.begin(), keys.end());
    std::sort(values.begin(), values.end(), less);
    values.erase(std::unique(values.begin(), values.end(), [&](const T& a, const T& b) {
        return !less(a, b) && !less(b, a);
    }), values.end());

    struct Best { long long score; Count count; std::size_t last; };
    using S = std::optional<Best>;
    const auto merge = [](const S& a, const S& b) -> S {
        if (!a) return b;
        if (!b) return a;
        if (a->score != b->score) return a->score > b->score ? a : b;
        return Best{a->score, a->count + b->count, std::min(a->last, b->last)};
    };
    SegmentTree<S, decltype(merge)> st(values.size(), std::nullopt, merge);
    std::vector<std::size_t> prev(n, n);
    for (std::size_t i = 0; i < n; ++i) {
        const auto p = static_cast<std::size_t>(
            std::lower_bound(values.begin(), values.end(), keys[i], less) - values.begin());
        const auto before = st.fold(0, p + !strict);
        S cur = Best{weights[i], one, i};
        if (before && before->score >= 0) {
            if (weights[i] > std::numeric_limits<long long>::max() - before->score)
                throw std::overflow_error("monotone subsequence score");
            const auto combined = before->score + weights[i];
            if (combined > weights[i]) {
                cur = Best{combined, before->count, i};
                prev[i] = before->last;
            } else cur->count = cur->count + before->count;
        }
        st.set(p, merge(st.get(p), cur));
    }
    const auto best = *st.all_fold();
    MonotoneSubsequenceResult<Count> result{best.score, best.count, {}};
    for (auto i = best.last; i != n; i = prev[i]) result.indices.push_back(i);
    std::reverse(result.indices.begin(), result.indices.end());
    return result;
}

} // namespace eez::daily
