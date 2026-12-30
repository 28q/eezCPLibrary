---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineRangeInversions.hpp
    title: "\u533A\u9593\u8EE2\u5012\u6570\u30FB\u533A\u9593\u53CD\u8EE2\u6570\u306E\
      \u4E00\u62EC\u8A08\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/dp/MinimaxSequencePartition.hpp
    title: "\u533A\u9593\u548C\u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u5316\u3059\
      \u308B\u5206\u5272"
  - icon: ':warning:'
    path: daily/dp/MonotoneSubsequenceOpt.hpp
    title: "\u6700\u5927\u91CD\u307F\u306E\u5358\u8ABF\u90E8\u5206\u5217"
  - icon: ':warning:'
    path: daily/dp/SubsetPartition.hpp
    title: "\u90E8\u5206\u96C6\u5408\u306E\u6700\u5C0F\u8CBB\u7528\u5206\u5272"
  - icon: ':warning:'
    path: daily/optimization/TwoMachineFlowShop.hpp
    title: "2\u6A5F\u68B0\u30D5\u30ED\u30FC\u30B7\u30E7\u30C3\u30D7\u306E\u6700\u77ED\
      \u5B8C\u4E86\u6642\u523B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeInversions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeInversions.hpp.html\n\
    #line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 5 \"daily/data-structure/FenwickTree.hpp\"\n#include <stdexcept>\n\
    #line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n    static\
    \ std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }\n\npublic:\n\
    \    using size_type = std::size_t;\n    explicit FenwickTree(size_type n) : tree_(n,\
    \ T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 7 \"daily/algorithm/OfflineRangeInversions.hpp\"\n#include <climits>\n#include\
    \ <functional>\n#line 13 \"daily/algorithm/OfflineRangeInversions.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T, class Compare = std::less<>>\nstd::vector<long\
    \ long> offline_range_inversions(\n    std::span<const T> a, std::span<const std::pair<int,\
    \ int>> queries, Compare less = {}) {\n    if (a.size() > INT_MAX || queries.size()\
    \ > INT_MAX) throw std::length_error(\"offline inversions\");\n    const int n\
    \ = static_cast<int>(a.size());\n    for (auto [l, r] : queries)\n        if (l\
    \ < 0 || l > r || r > n) throw std::out_of_range(\"offline inversions query\"\
    );\n    if (queries.empty()) return {};\n    std::vector<T> keys(a.begin(), a.end());\n\
    \    std::sort(keys.begin(), keys.end(), less);\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end(), [&](const T& x, const T& y) {\n        return !less(x, y) && !less(y,\
    \ x);\n    }), keys.end());\n    std::vector<std::size_t> ranks;\n    for (const\
    \ auto& x : a) ranks.push_back(static_cast<std::size_t>(\n        std::lower_bound(keys.begin(),\
    \ keys.end(), x, less) - keys.begin()));\n    struct State {\n        const std::vector<std::size_t>&\
    \ rank;\n        FenwickTree<int> freq;\n        std::vector<long long> ans;\n\
    \        long long inversions = 0;\n        int width = 0;\n        void add_left(int\
    \ i) { inversions += freq.prefix_sum(rank[i]); freq.add(rank[i], 1); ++width;\
    \ }\n        void add_right(int i) { inversions += width - freq.prefix_sum(rank[i]\
    \ + 1); freq.add(rank[i], 1); ++width; }\n        void remove_left(int i) { inversions\
    \ -= freq.prefix_sum(rank[i]); freq.add(rank[i], -1); --width; }\n        void\
    \ remove_right(int i) { inversions -= width - freq.prefix_sum(rank[i] + 1); freq.add(rank[i],\
    \ -1); --width; }\n        void answer(std::size_t i) { ans[i] = inversions; }\n\
    \    } state{ranks, FenwickTree<int>(keys.size()), std::vector<long long>(queries.size())};\n\
    \    run_mo(n, queries, state);\n    return std::move(state.ans);\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/dp/MinimaxSequencePartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MinimaxSequencePartition.hpp.html\n\
    #line 5 \"daily/dp/MinimaxSequencePartition.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#line 12 \"daily/dp/MinimaxSequencePartition.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct MinimaxSequencePartitionResult {\n    std::uint64_t maximum_sum;\n\
    \    std::vector<std::size_t> cuts; // includes 0 and N\n};\n\ninline MinimaxSequencePartitionResult\
    \ minimax_sequence_partition(\n    std::span<const std::uint64_t> a, std::size_t\
    \ k) {\n    const auto n = a.size();\n    if (k > n || (!k && n)) throw std::invalid_argument(\"\
    minimax partition count\");\n    if (!n) return {0, {0}};\n    auto lo = *std::max_element(a.begin(),\
    \ a.end());\n    const auto feasible = [&](std::uint64_t cap) {\n        std::size_t\
    \ groups = 1;\n        std::uint64_t sum = 0;\n        for (auto x : a) {\n  \
    \          if (x > cap) return false;\n            if (x > cap - sum) {\n    \
    \            if (++groups > k) return false;\n                sum = 0;\n     \
    \       }\n            sum += x;\n        }\n        return true;\n    };\n  \
    \  constexpr auto limit = std::numeric_limits<std::uint64_t>::max();\n    std::uint64_t\
    \ hi = 0;\n    for (auto x : a) {\n        if (x > limit - hi) { hi = limit; break;\
    \ }\n        hi += x;\n    }\n    if (!feasible(hi)) throw std::overflow_error(\"\
    minimax partition sum\");\n    while (lo < hi) {\n        const auto mid = std::midpoint(lo,\
    \ hi);\n        if (feasible(mid)) hi = mid;\n        else lo = mid + 1;\n   \
    \ }\n\n    // Split as late as possible unless the suffix needs singleton groups.\n\
    \    std::vector<std::size_t> cuts{0};\n    std::uint64_t sum = 0;\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (a[i] > lo - sum || (cuts.size() < k && k -\
    \ cuts.size() == n - i)) {\n            cuts.push_back(i);\n            sum =\
    \ 0;\n        }\n        sum += a[i];\n    }\n    cuts.push_back(n);\n    return\
    \ {lo, std::move(cuts)};\n}\n\n} // namespace eez::daily\n#line 2 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/MonotoneSubsequenceOpt.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ segment_tree_detail {\ninline std::size_t leaves(std::size_t n) {\n    constexpr\
    \ auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max() / 2);\n\
    \    if (n > limit) throw std::length_error(\"segment tree size\");\n    return\
    \ std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S, class Op>\n\
    class SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\n    void pull(I\
    \ k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"segment\
    \ tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op op)\n\
    \        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 8 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n#include\
    \ <optional>\n#line 12 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Count>\nstruct MonotoneSubsequenceResult {\n    long long\
    \ score;\n    Count count;\n    std::vector<std::size_t> indices;\n};\n\n// Nonempty\
    \ subsequences only; equal scores count all distinct index sets.\ntemplate<class\
    \ T, class Count, class Compare = std::less<>>\nstd::optional<MonotoneSubsequenceResult<Count>>\
    \ monotone_subsequence_opt(\n    std::span<const T> keys, std::span<const long\
    \ long> weights, Count one,\n    bool strict = true, Compare less = {}) {\n  \
    \  const std::size_t n = keys.size();\n    if (n != weights.size()) throw std::invalid_argument(\"\
    key and weight sizes differ\");\n    if (!n) return std::nullopt;\n    std::vector<T>\
    \ values(keys.begin(), keys.end());\n    std::sort(values.begin(), values.end(),\
    \ less);\n    values.erase(std::unique(values.begin(), values.end(), [&](const\
    \ T& a, const T& b) {\n        return !less(a, b) && !less(b, a);\n    }), values.end());\n\
    \n    struct Best { long long score; Count count; std::size_t last; };\n    using\
    \ S = std::optional<Best>;\n    const auto merge = [](const S& a, const S& b)\
    \ -> S {\n        if (!a) return b;\n        if (!b) return a;\n        if (a->score\
    \ != b->score) return a->score > b->score ? a : b;\n        return Best{a->score,\
    \ a->count + b->count, std::min(a->last, b->last)};\n    };\n    SegmentTree<S,\
    \ decltype(merge)> st(values.size(), std::nullopt, merge);\n    std::vector<std::size_t>\
    \ prev(n, n);\n    for (std::size_t i = 0; i < n; ++i) {\n        const auto p\
    \ = static_cast<std::size_t>(\n            std::lower_bound(values.begin(), values.end(),\
    \ keys[i], less) - values.begin());\n        const auto before = st.fold(0, p\
    \ + !strict);\n        S cur = Best{weights[i], one, i};\n        if (before &&\
    \ before->score >= 0) {\n            if (weights[i] > std::numeric_limits<long\
    \ long>::max() - before->score)\n                throw std::overflow_error(\"\
    monotone subsequence score\");\n            const auto combined = before->score\
    \ + weights[i];\n            if (combined > weights[i]) {\n                cur\
    \ = Best{combined, before->count, i};\n                prev[i] = before->last;\n\
    \            } else cur->count = cur->count + before->count;\n        }\n    \
    \    st.set(p, merge(st.get(p), cur));\n    }\n    const auto best = *st.all_fold();\n\
    \    MonotoneSubsequenceResult<Count> result{best.score, best.count, {}};\n  \
    \  for (auto i = best.last; i != n; i = prev[i]) result.indices.push_back(i);\n\
    \    std::reverse(result.indices.begin(), result.indices.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/dp/SubsetPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubsetPartition.hpp.html\n\
    #line 8 \"daily/dp/SubsetPartition.hpp\"\n\nnamespace eez::daily {\n\nstruct SubsetPartitionResult\
    \ {\n    long long cost;\n    std::vector<std::size_t> blocks;\n};\n\n// block_cost(mask)\
    \ returns optional<long long>; nullopt forbids the block.\ntemplate<class Cost>\n\
    std::optional<SubsetPartitionResult> subset_partition(int n, Cost block_cost)\
    \ {\n    if (n < 0 || n > 20) throw std::invalid_argument(\"subset partition size\"\
    );\n    const auto size = std::size_t{1} << n;\n    std::vector<std::optional<long\
    \ long>> cost(size), dp(size);\n    std::vector<std::size_t> choice(size);\n \
    \   for (std::size_t s = 1; s < size; ++s) cost[s] = block_cost(s);\n    dp[0]\
    \ = 0;\n    for (std::size_t s = 1; s < size; ++s) {\n        const auto first\
    \ = s & (std::size_t{0} - s);\n        const auto rest = s ^ first;\n        for\
    \ (auto t = rest;; t = (t - 1) & rest) {\n            const auto b = t | first;\n\
    \            if (cost[b] && dp[s ^ b]) {\n                const auto x = *cost[b],\
    \ y = *dp[s ^ b];\n                if ((x > 0 && y > std::numeric_limits<long\
    \ long>::max() - x) ||\n                    (x < 0 && y < std::numeric_limits<long\
    \ long>::min() - x))\n                    throw std::overflow_error(\"subset partition\
    \ cost\");\n                const auto z = x + y;\n                if (!dp[s]\
    \ || z < *dp[s]) {\n                    dp[s] = z;\n                    choice[s]\
    \ = b;\n                }\n            }\n            if (!t) break;\n       \
    \ }\n    }\n    if (!dp.back()) return std::nullopt;\n    SubsetPartitionResult\
    \ result{*dp.back(), {}};\n    for (auto s = size - 1; s; s ^= choice[s]) result.blocks.push_back(choice[s]);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/TwoMachineFlowShop.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/TwoMachineFlowShop.hpp.html\n\
    #line 10 \"daily/optimization/TwoMachineFlowShop.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct FlowShopJob { std::uint64_t first, second; };\n\nstruct TwoMachineFlowShopResult\
    \ {\n    std::uint64_t makespan;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t>\
    \ first_finish, second_finish; // indexed by original job ID\n};\n\ninline TwoMachineFlowShopResult\
    \ two_machine_flow_shop(std::span<const FlowShopJob> jobs) {\n    TwoMachineFlowShopResult\
    \ ans{0, {}, std::vector<std::uint64_t>(jobs.size()),\n                      \
    \         std::vector<std::uint64_t>(jobs.size())};\n    for (std::size_t i =\
    \ 0; i < jobs.size(); ++i) ans.order.push_back(i);\n    std::sort(ans.order.begin(),\
    \ ans.order.end(), [&](std::size_t i, std::size_t j) {\n        const auto a =\
    \ jobs[i], b = jobs[j];\n        const bool early_a = a.first <= a.second, early_b\
    \ = b.first <= b.second;\n        if (early_a != early_b) return early_a;\n  \
    \      const auto x = early_a ? a.first : a.second, y = early_b ? b.first : b.second;\n\
    \        if (x == y) return i < j;\n        return early_a ? x < y : x > y;\n\
    \    });\n    const auto add = [](std::uint64_t x, std::uint64_t y) {\n      \
    \  if (x > std::numeric_limits<std::uint64_t>::max() - y)\n            throw std::overflow_error(\"\
    flow shop makespan\");\n        return x + y;\n    };\n    std::uint64_t first\
    \ = 0, second = 0;\n    for (auto i : ans.order) {\n        first = add(first,\
    \ jobs[i].first);\n        second = add(std::max(first, second), jobs[i].second);\n\
    \        ans.first_finish[i] = first;\n        ans.second_finish[i] = second;\n\
    \    }\n    ans.makespan = second;\n    return ans;\n}\n\n} // namespace eez::daily\n\
    #line 14 \"tests/daily_partition_and_order.cpp\"\n#include <random>\n#line 17\
    \ \"tests/daily_partition_and_order.cpp\"\n\nusing namespace eez::daily;\nusing\
    \ U = std::uint64_t;\nusing L = long long;\n\ntemplate<class F> void overflow(F\
    \ test) {\n    bool hit = false;\n    try { test(); } catch (const std::overflow_error&)\
    \ { hit = true; }\n    assert(hit);\n}\n\nint main() {\n    std::mt19937 rng(323232);\n\
    \    for (int trial = 0; trial < 450; ++trial) {\n        const int n = rng()\
    \ % 11;\n        std::vector<int> a(n);\n        std::vector<L> w(n);\n      \
    \  for (int i = 0; i < n; ++i) {\n            a[i] = int(rng() % 5) - 2;\n   \
    \         w[i] = int(rng() % 9) - 4;\n        }\n        for (bool strict : {false,true})\
    \ for (bool reverse : {false,true}) {\n            const auto less = [=](int x,\
    \ int y) { return reverse ? x > y : x < y; };\n            const auto got = monotone_subsequence_opt<int>(a,\
    \ w, U(1), strict, less);\n            std::optional<L> best;\n            U count\
    \ = 0;\n            for (int mask = 1; mask < (1 << n); ++mask) {\n          \
    \      bool ok = true;\n                L score = 0;\n                int last\
    \ = -1;\n                for (int i = 0; i < n; ++i) if (mask & (1 << i)) {\n\
    \                    if (last != -1 && (less(a[i], a[last]) || (strict && a[i]\
    \ == a[last]))) ok = false;\n                    score += w[i];\n            \
    \        last = i;\n                }\n                if (!ok) continue;\n  \
    \              if (!best || score > *best) best = score, count = 0;\n        \
    \        if (score == *best) ++count;\n            }\n            assert(bool(got)\
    \ == bool(best));\n            if (!got) continue;\n            assert(got->score\
    \ == best && got->count == count);\n            L score = 0;\n            int\
    \ last = -1;\n            for (auto i : got->indices) {\n                assert(i\
    \ < a.size() && int(i) > last);\n                assert(last == -1 || (!less(a[i],\
    \ a[last]) && (!strict || a[i] != a[last])));\n                score += w[i];\n\
    \                last = int(i);\n            }\n            assert(last != -1\
    \ && score == best);\n        }\n        std::vector<std::pair<int,int>> qs;\n\
    \        for (int i = 0; i <= n; ++i) for (int j = i; j <= n; ++j) qs.emplace_back(i,j);\n\
    \        const auto got = offline_range_inversions<int>(a, qs, std::greater<>());\n\
    \        for (std::size_t k = 0; k < qs.size(); ++k) {\n            const auto\
    \ [l,r] = qs[k];\n            L count = 0;\n            for (int i = l; i < r;\
    \ ++i) for (int j = i + 1; j < r; ++j) count += a[i] < a[j];\n            assert(got[k]\
    \ == count);\n        }\n    }\n    for (int z = 0; z < 280; ++z) {\n        const\
    \ int n = rng() % 8, sz = 1 << n;\n        std::vector<std::optional<L>> cost(sz);\n\
    \        for (int i = 1; i < sz; ++i) if (rng() % 4) cost[i] = int(rng() % 37)\
    \ - 18;\n        std::optional<L> want;\n        std::vector<int> b;\n       \
    \ const auto rec = [&](auto&& self,int i) -> void {\n            if (i == n) {\n\
    \                L sum = 0;\n                for (auto mask : b) {\n         \
    \           if (!cost[mask]) return;\n                    sum += *cost[mask];\n\
    \                }\n                if (!want || sum < *want) want = sum;\n  \
    \              return;\n            }\n            for (std::size_t j = 0; j <\
    \ b.size(); ++j) {\n                b[j] ^= 1 << i;\n                self(self,i\
    \ + 1);\n                b[j] ^= 1 << i;\n            }\n            b.push_back(1\
    \ << i);\n            self(self,i + 1);\n            b.pop_back();\n        };\n\
    \        rec(rec,0);\n        const auto got = subset_partition(n,[&](auto s)\
    \ { return cost[s]; });\n        assert(bool(want) == bool(got));\n        if\
    \ (!got) continue;\n        assert(got->cost == want);\n        std::size_t used\
    \ = 0;\n        L sum = 0;\n        for (auto s : got->blocks) {\n           \
    \ assert(s && s < cost.size() && !(s & used) && cost[s]);\n            used |=\
    \ s;\n            sum += *cost[s];\n        }\n        assert(int(used) == sz\
    \ - 1 && sum == want);\n    }\n    for (int z = 0; z < 350; ++z) {\n        const\
    \ int n = rng() % 8;\n        std::vector<FlowShopJob> jobs(n);\n        for (auto&\
    \ j : jobs) j = {rng()%18, rng()%18};\n        const auto got = two_machine_flow_shop(jobs);\n\
    \        auto order = got.order;\n        std::sort(order.begin(),order.end());\n\
    \        assert(order.size() == jobs.size());\n        for (std::size_t i = 0;\
    \ i < order.size(); ++i) assert(order[i] == i);\n        const auto duration =\
    \ [&](const auto& seq, bool check) {\n            U a = 0, b = 0;\n          \
    \  for (auto i : seq) {\n                a += jobs[i].first;\n               \
    \ b = std::max(a,b) + jobs[i].second;\n                if (check) assert(a ==\
    \ got.first_finish[i] && b == got.second_finish[i]);\n            }\n        \
    \    return b;\n        };\n        U best = duration(got.order,true);\n     \
    \   do { best = std::min(best,duration(order,false)); }\n        while (std::next_permutation(order.begin(),\
    \ order.end()));\n        assert(got.makespan == best);\n    }\n    for (int z\
    \ = 0; z < 600; ++z) {\n        const int n = 1 + rng()%11, k = 1 + rng()%n;\n\
    \        std::vector<U> a(n);\n        for (auto& x : a) x = rng()%13;\n     \
    \   U best = std::numeric_limits<U>::max();\n        for (unsigned mask = 0; mask\
    \ < (1U << (n - 1)); ++mask) {\n            if (std::popcount(mask) != k - 1)\
    \ continue;\n            U mx = 0, cur = 0;\n            for (int i = 0; i < n;\
    \ ++i) {\n                cur += a[i];\n                if ((mask & (1U << i))\
    \ || i+1 == n) mx = std::max(mx,cur), cur = 0;\n            }\n            best\
    \ = std::min(best,mx);\n        }\n        const auto got = minimax_sequence_partition(a,k);\n\
    \        assert(got.maximum_sum == best && got.cuts.size() == std::size_t(k+1));\n\
    \        assert(got.cuts.front() == 0 && got.cuts.back() == a.size());\n     \
    \   for (int i = 0; i < k; ++i) {\n            assert(got.cuts[i] < got.cuts[i+1]);\n\
    \            assert(std::accumulate(a.begin()+got.cuts[i],a.begin()+got.cuts[i+1],U(0))\
    \ <= best);\n        }\n    }\n    constexpr auto umax = std::numeric_limits<U>::max();\n\
    \    constexpr auto lmax = std::numeric_limits<L>::max();\n    constexpr auto\
    \ lmin = std::numeric_limits<L>::min();\n    assert(minimax_sequence_partition({},0).cuts\
    \ == std::vector<std::size_t>{0});\n    const U big[]{umax,umax,0};\n    assert(minimax_sequence_partition(big,2).maximum_sum\
    \ == umax);\n    overflow([&]{ (void)minimax_sequence_partition(big,1); });\n\
    \    const FlowShopJob big_jobs[]{{0,umax},{umax,0}};\n    assert(two_machine_flow_shop(big_jobs).makespan\
    \ == umax);\n    const FlowShopJob over_job[]{{umax,1}};\n    overflow([&]{ (void)two_machine_flow_shop(over_job);\
    \ });\n    const int pair[]{0,1};\n    const L low[]{lmin,-1}, high[]{lmax,1};\n\
    \    assert(monotone_subsequence_opt<int>(pair,low,U(1))->score == -1);\n    assert(monotone_subsequence_opt<int>(std::span(pair).first(1),std::span(low).first(1),U(1))->score\
    \ == lmin);\n    overflow([&]{ (void)monotone_subsequence_opt<int>(pair,high,U(1));\
    \ });\n    overflow([&]{ (void)subset_partition(2,[&](auto s)->std::optional<L>\
    \ { return s==3 ? 0 : lmin; }); });\n    assert(subset_partition(1,[&](auto s){\
    \ assert(s==1); return lmin; })->cost == lmin);\n}\n"
  code: "#include \"../daily/algorithm/OfflineRangeInversions.hpp\"\n#include \"../daily/dp/MinimaxSequencePartition.hpp\"\
    \n#include \"../daily/dp/MonotoneSubsequenceOpt.hpp\"\n#include \"../daily/dp/SubsetPartition.hpp\"\
    \n#include \"../daily/optimization/TwoMachineFlowShop.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\nusing\
    \ U = std::uint64_t;\nusing L = long long;\n\ntemplate<class F> void overflow(F\
    \ test) {\n    bool hit = false;\n    try { test(); } catch (const std::overflow_error&)\
    \ { hit = true; }\n    assert(hit);\n}\n\nint main() {\n    std::mt19937 rng(323232);\n\
    \    for (int trial = 0; trial < 450; ++trial) {\n        const int n = rng()\
    \ % 11;\n        std::vector<int> a(n);\n        std::vector<L> w(n);\n      \
    \  for (int i = 0; i < n; ++i) {\n            a[i] = int(rng() % 5) - 2;\n   \
    \         w[i] = int(rng() % 9) - 4;\n        }\n        for (bool strict : {false,true})\
    \ for (bool reverse : {false,true}) {\n            const auto less = [=](int x,\
    \ int y) { return reverse ? x > y : x < y; };\n            const auto got = monotone_subsequence_opt<int>(a,\
    \ w, U(1), strict, less);\n            std::optional<L> best;\n            U count\
    \ = 0;\n            for (int mask = 1; mask < (1 << n); ++mask) {\n          \
    \      bool ok = true;\n                L score = 0;\n                int last\
    \ = -1;\n                for (int i = 0; i < n; ++i) if (mask & (1 << i)) {\n\
    \                    if (last != -1 && (less(a[i], a[last]) || (strict && a[i]\
    \ == a[last]))) ok = false;\n                    score += w[i];\n            \
    \        last = i;\n                }\n                if (!ok) continue;\n  \
    \              if (!best || score > *best) best = score, count = 0;\n        \
    \        if (score == *best) ++count;\n            }\n            assert(bool(got)\
    \ == bool(best));\n            if (!got) continue;\n            assert(got->score\
    \ == best && got->count == count);\n            L score = 0;\n            int\
    \ last = -1;\n            for (auto i : got->indices) {\n                assert(i\
    \ < a.size() && int(i) > last);\n                assert(last == -1 || (!less(a[i],\
    \ a[last]) && (!strict || a[i] != a[last])));\n                score += w[i];\n\
    \                last = int(i);\n            }\n            assert(last != -1\
    \ && score == best);\n        }\n        std::vector<std::pair<int,int>> qs;\n\
    \        for (int i = 0; i <= n; ++i) for (int j = i; j <= n; ++j) qs.emplace_back(i,j);\n\
    \        const auto got = offline_range_inversions<int>(a, qs, std::greater<>());\n\
    \        for (std::size_t k = 0; k < qs.size(); ++k) {\n            const auto\
    \ [l,r] = qs[k];\n            L count = 0;\n            for (int i = l; i < r;\
    \ ++i) for (int j = i + 1; j < r; ++j) count += a[i] < a[j];\n            assert(got[k]\
    \ == count);\n        }\n    }\n    for (int z = 0; z < 280; ++z) {\n        const\
    \ int n = rng() % 8, sz = 1 << n;\n        std::vector<std::optional<L>> cost(sz);\n\
    \        for (int i = 1; i < sz; ++i) if (rng() % 4) cost[i] = int(rng() % 37)\
    \ - 18;\n        std::optional<L> want;\n        std::vector<int> b;\n       \
    \ const auto rec = [&](auto&& self,int i) -> void {\n            if (i == n) {\n\
    \                L sum = 0;\n                for (auto mask : b) {\n         \
    \           if (!cost[mask]) return;\n                    sum += *cost[mask];\n\
    \                }\n                if (!want || sum < *want) want = sum;\n  \
    \              return;\n            }\n            for (std::size_t j = 0; j <\
    \ b.size(); ++j) {\n                b[j] ^= 1 << i;\n                self(self,i\
    \ + 1);\n                b[j] ^= 1 << i;\n            }\n            b.push_back(1\
    \ << i);\n            self(self,i + 1);\n            b.pop_back();\n        };\n\
    \        rec(rec,0);\n        const auto got = subset_partition(n,[&](auto s)\
    \ { return cost[s]; });\n        assert(bool(want) == bool(got));\n        if\
    \ (!got) continue;\n        assert(got->cost == want);\n        std::size_t used\
    \ = 0;\n        L sum = 0;\n        for (auto s : got->blocks) {\n           \
    \ assert(s && s < cost.size() && !(s & used) && cost[s]);\n            used |=\
    \ s;\n            sum += *cost[s];\n        }\n        assert(int(used) == sz\
    \ - 1 && sum == want);\n    }\n    for (int z = 0; z < 350; ++z) {\n        const\
    \ int n = rng() % 8;\n        std::vector<FlowShopJob> jobs(n);\n        for (auto&\
    \ j : jobs) j = {rng()%18, rng()%18};\n        const auto got = two_machine_flow_shop(jobs);\n\
    \        auto order = got.order;\n        std::sort(order.begin(),order.end());\n\
    \        assert(order.size() == jobs.size());\n        for (std::size_t i = 0;\
    \ i < order.size(); ++i) assert(order[i] == i);\n        const auto duration =\
    \ [&](const auto& seq, bool check) {\n            U a = 0, b = 0;\n          \
    \  for (auto i : seq) {\n                a += jobs[i].first;\n               \
    \ b = std::max(a,b) + jobs[i].second;\n                if (check) assert(a ==\
    \ got.first_finish[i] && b == got.second_finish[i]);\n            }\n        \
    \    return b;\n        };\n        U best = duration(got.order,true);\n     \
    \   do { best = std::min(best,duration(order,false)); }\n        while (std::next_permutation(order.begin(),\
    \ order.end()));\n        assert(got.makespan == best);\n    }\n    for (int z\
    \ = 0; z < 600; ++z) {\n        const int n = 1 + rng()%11, k = 1 + rng()%n;\n\
    \        std::vector<U> a(n);\n        for (auto& x : a) x = rng()%13;\n     \
    \   U best = std::numeric_limits<U>::max();\n        for (unsigned mask = 0; mask\
    \ < (1U << (n - 1)); ++mask) {\n            if (std::popcount(mask) != k - 1)\
    \ continue;\n            U mx = 0, cur = 0;\n            for (int i = 0; i < n;\
    \ ++i) {\n                cur += a[i];\n                if ((mask & (1U << i))\
    \ || i+1 == n) mx = std::max(mx,cur), cur = 0;\n            }\n            best\
    \ = std::min(best,mx);\n        }\n        const auto got = minimax_sequence_partition(a,k);\n\
    \        assert(got.maximum_sum == best && got.cuts.size() == std::size_t(k+1));\n\
    \        assert(got.cuts.front() == 0 && got.cuts.back() == a.size());\n     \
    \   for (int i = 0; i < k; ++i) {\n            assert(got.cuts[i] < got.cuts[i+1]);\n\
    \            assert(std::accumulate(a.begin()+got.cuts[i],a.begin()+got.cuts[i+1],U(0))\
    \ <= best);\n        }\n    }\n    constexpr auto umax = std::numeric_limits<U>::max();\n\
    \    constexpr auto lmax = std::numeric_limits<L>::max();\n    constexpr auto\
    \ lmin = std::numeric_limits<L>::min();\n    assert(minimax_sequence_partition({},0).cuts\
    \ == std::vector<std::size_t>{0});\n    const U big[]{umax,umax,0};\n    assert(minimax_sequence_partition(big,2).maximum_sum\
    \ == umax);\n    overflow([&]{ (void)minimax_sequence_partition(big,1); });\n\
    \    const FlowShopJob big_jobs[]{{0,umax},{umax,0}};\n    assert(two_machine_flow_shop(big_jobs).makespan\
    \ == umax);\n    const FlowShopJob over_job[]{{umax,1}};\n    overflow([&]{ (void)two_machine_flow_shop(over_job);\
    \ });\n    const int pair[]{0,1};\n    const L low[]{lmin,-1}, high[]{lmax,1};\n\
    \    assert(monotone_subsequence_opt<int>(pair,low,U(1))->score == -1);\n    assert(monotone_subsequence_opt<int>(std::span(pair).first(1),std::span(low).first(1),U(1))->score\
    \ == lmin);\n    overflow([&]{ (void)monotone_subsequence_opt<int>(pair,high,U(1));\
    \ });\n    overflow([&]{ (void)subset_partition(2,[&](auto s)->std::optional<L>\
    \ { return s==3 ? 0 : lmin; }); });\n    assert(subset_partition(1,[&](auto s){\
    \ assert(s==1); return lmin; })->cost == lmin);\n}\n"
  dependsOn:
  - daily/algorithm/OfflineRangeInversions.hpp
  - daily/algorithm/MoOrder.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/dp/MinimaxSequencePartition.hpp
  - daily/dp/MonotoneSubsequenceOpt.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/dp/SubsetPartition.hpp
  - daily/optimization/TwoMachineFlowShop.hpp
  isVerificationFile: false
  path: tests/daily_partition_and_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_partition_and_order.cpp
layout: document
redirect_from:
- /library/tests/daily_partition_and_order.cpp
- /library/tests/daily_partition_and_order.cpp.html
title: tests/daily_partition_and_order.cpp
---
