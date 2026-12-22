---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarraySumIndex.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E\u548C\u306E\u500B\u6570\u30FB\u9806\u5E8F\
      \u7D71\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/dp/IntervalSumPartitionCount.hpp
    title: "\u5404\u533A\u9593\u306E\u548C\u306B\u7BC4\u56F2\u6761\u4EF6\u304C\u3042\
      \u308B\u5206\u5272\u306E\u6570"
  - icon: ':warning:'
    path: daily/dp/RollbackSubsetSum.hpp
    title: "\u8FFD\u52A0\u3092\u5DFB\u304D\u623B\u305B\u308B\u90E8\u5206\u548C\u5230\
      \u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/optimization/BoundedLengthMaxSubarray.hpp
    title: "\u9577\u3055\u5236\u7D04\u3064\u304D\u6700\u5927\u90E8\u5206\u914D\u5217\
      \u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SubarraySumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 6 \"daily/data-structure/FenwickTree.hpp\"\
    \n#include <utility>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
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
    \ 5 \"daily/algorithm/SubarraySumIndex.hpp\"\n#include <algorithm>\n#line 9 \"\
    daily/algorithm/SubarraySumIndex.hpp\"\n#include <numeric>\n#include <optional>\n\
    #line 14 \"daily/algorithm/SubarraySumIndex.hpp\"\n\nnamespace eez::daily {\n\n\
    class SubarraySumIndex {\n    using I = std::int64_t;\n    using U = std::uint64_t;\n\
    \    std::vector<I> prefix_, sorted_;\n    std::vector<std::size_t> ranks_;\n\
    \    I min_ = std::numeric_limits<I>::max(), max_ = std::numeric_limits<I>::min();\n\
    \npublic:\n    explicit SubarraySumIndex(std::span<const I> a) {\n        // This\
    \ bound ensures both all frequency counters and the result fit.\n        if (a.size()\
    \ > std::numeric_limits<std::int32_t>::max())\n            throw std::length_error(\"\
    subarray sum index\");\n        prefix_ = signed_prefix_detail::prefix(a);\n \
    \       I small = 0, large = 0;\n        for (std::size_t i = 1; i < prefix_.size();\
    \ ++i) {\n            I x = prefix_[i];\n            min_ = std::min(min_, signed_prefix_detail::checked_difference(x,\
    \ large));\n            max_ = std::max(max_, signed_prefix_detail::checked_difference(x,\
    \ small));\n            small = std::min(small, x);\n            large = std::max(large,\
    \ x);\n        }\n        sorted_ = prefix_;\n        std::sort(sorted_.begin(),\
    \ sorted_.end());\n        sorted_.erase(std::unique(sorted_.begin(), sorted_.end()),\
    \ sorted_.end());\n        for (I x : prefix_) ranks_.push_back(static_cast<std::size_t>(\n\
    \            std::lower_bound(sorted_.begin(), sorted_.end(), x) - sorted_.begin()));\n\
    \    }\n    U size() const noexcept {\n        const U n = prefix_.size() - 1;\n\
    \        return n*(n+1)/2;\n    }\n    U count_at_most(I k) const {\n        if\
    \ (k < min_) return 0;\n        if (k >= max_) return size();\n        FenwickTree<std::int32_t>\
    \ fw(sorted_.size());\n        U ans = 0;\n        for (std::size_t i = 0; i <\
    \ prefix_.size(); ++i) {\n            const auto pos = std::partition_point(sorted_.begin(),\
    \ sorted_.end(), [&](I p) {\n                return signed_prefix_detail::difference_greater(prefix_[i],\
    \ p, k);\n            }) - sorted_.begin();\n            ans += i - static_cast<std::size_t>(fw.prefix_sum(static_cast<std::size_t>(pos)));\n\
    \            // At most N entries are ever inserted (even when N=INT32_MAX).\n\
    \            if (i + 1 < prefix_.size()) fw.add(ranks_[i], 1);\n        }\n  \
    \      return ans;\n    }\n    U count_between(I low, I high) const {\n      \
    \  if (high < low) return 0;\n        return count_at_most(high) -\n         \
    \   (low == std::numeric_limits<I>::min() ? 0 : count_at_most(low-1));\n    }\n\
    \    // Zero-based, with multiplicity, over all nonempty subarrays.\n    std::optional<I>\
    \ kth(U k) const {\n        if (k >= size()) return std::nullopt;\n        auto\
    \ a = min_, b = max_;\n        while (a < b) {\n            auto m = std::midpoint(a,b);\n\
    \            if (count_at_most(m) > k) b = m;\n            else a = m + 1;\n \
    \       }\n        return a;\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/dp/IntervalSumPartitionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/IntervalSumPartitionCount.hpp.html\n\
    #line 10 \"daily/dp/IntervalSumPartitionCount.hpp\"\n\nnamespace eez::daily {\n\
    \n// Number of partitions into exactly groups nonempty ranges with sums in [low,\
    \ high].\ntemplate<class Count>\nCount interval_sum_partition_count(std::span<const\
    \ std::int64_t> a, std::size_t groups,\n                                   std::int64_t\
    \ low, std::int64_t high, Count one) {\n    using I = std::int64_t;\n    if (!groups)\
    \ return a.empty() ? one : Count{};\n    const auto n = a.size();\n    if (groups\
    \ > n || high < low) return Count{};\n    const auto prefix = signed_prefix_detail::prefix(a);\n\
    \    auto sorted = prefix;\n    std::sort(sorted.begin(), sorted.end());\n   \
    \ sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());\n   \
    \ std::vector<std::size_t> ranks, left, right;\n    for (I s : prefix) {\n   \
    \     ranks.push_back(std::lower_bound(sorted.begin(), sorted.end(), s) - sorted.begin());\n\
    \        left.push_back(std::partition_point(sorted.begin(), sorted.end(), [&](I\
    \ p) {\n            return signed_prefix_detail::difference_greater(s, p, high);\n\
    \        }) - sorted.begin());\n        right.push_back(std::partition_point(sorted.begin(),\
    \ sorted.end(), [&](I p) {\n            return !signed_prefix_detail::difference_less(s,\
    \ p, low);\n        }) - sorted.begin());\n    }\n    std::vector<Count> old(n+1),\
    \ next(n+1);\n    old[0] = one;\n    for (std::size_t g = 0; g < groups; ++g)\
    \ {\n        FenwickTree<Count> fw(sorted.size());\n        for (std::size_t i\
    \ = 1; i <= n; ++i) {\n            fw.add(ranks[i-1], old[i-1]);\n           \
    \ next[i] = fw.sum(left[i], right[i]);\n        }\n        old.swap(next);\n \
    \       next[0] = Count{};\n    }\n    return old[n];\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/dp/RollbackSubsetSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/RollbackSubsetSum.hpp.html\n\
    #line 8 \"daily/dp/RollbackSubsetSum.hpp\"\n\nnamespace eez::daily {\n\nclass\
    \ RollbackSubsetSum {\n    using U = std::uint64_t;\n    std::size_t limit_;\n\
    \    std::vector<U> words_;\n    std::vector<std::pair<std::size_t,U>> changed_;\n\
    \    std::vector<std::size_t> starts_;\npublic:\n    explicit RollbackSubsetSum(std::size_t\
    \ limit) : limit_(limit), words_(limit/64 + 1) {\n        words_[0] = 1;\n   \
    \ }\n    bool contains(std::size_t value) const noexcept {\n        return value\
    \ <= limit_ && ((words_[value/64] >> (value%64)) & U{1});\n    }\n    std::size_t\
    \ snapshot() const noexcept { return starts_.size(); }\n    void push(std::size_t\
    \ value) {\n        starts_.push_back(changed_.size());\n        if (!value ||\
    \ value > limit_) return;\n        const auto offset = value/64, shift = value%64;\n\
    \        const auto last_bit = limit_%64;\n        for (std::size_t i = words_.size();\
    \ i-- > offset;) {\n            auto x = words_[i - offset] << shift;\n      \
    \      if (shift && i > offset) x |= words_[i - offset - 1] >> (64 - shift);\n\
    \            if (i + 1 == words_.size() && last_bit != 63)\n                x\
    \ &= (U{1} << (last_bit + 1)) - 1;\n            const auto next = words_[i] |\
    \ x;\n            if (next != words_[i]) {\n                changed_.emplace_back(i,\
    \ words_[i]);\n                words_[i] = next;\n            }\n        }\n \
    \   }\n    void rollback(std::size_t checkpoint) {\n        if (checkpoint > snapshot())\
    \ throw std::out_of_range(\"subset sum rollback\");\n        while (starts_.size()\
    \ > checkpoint) {\n            while (changed_.size() > starts_.back()) {\n  \
    \              const auto [i, value] = changed_.back();\n                words_[i]\
    \ = value;\n                changed_.pop_back();\n            }\n            starts_.pop_back();\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/BoundedLengthMaxSubarray.hpp.html\n\
    #line 7 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\n#include <deque>\n\
    #line 11 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\n#include <tuple>\n\
    \nnamespace eez::daily {\n\nstruct BoundedLengthSubarray {\n    std::int64_t sum;\n\
    \    std::size_t left, right;\n};\ninline std::optional<BoundedLengthSubarray>\
    \ bounded_length_max_subarray(\n    std::span<const std::int64_t> a, std::size_t\
    \ min_length, std::size_t max_length) {\n    if (!min_length || max_length < min_length)\n\
    \        throw std::invalid_argument(\"subarray length\");\n    if (a.size() <\
    \ min_length) return std::nullopt;\n    const auto prefix = signed_prefix_detail::prefix(a);\n\
    \    std::deque<std::size_t> min_queue;\n    std::optional<BoundedLengthSubarray>\
    \ ans;\n    for (std::size_t r = min_length; r <= a.size(); ++r) {\n        const\
    \ auto l = r - min_length;\n        while (!min_queue.empty() && prefix[min_queue.back()]\
    \ > prefix[l]) min_queue.pop_back();\n        min_queue.push_back(l);\n      \
    \  if (r > max_length)\n            while (min_queue.front() < r - max_length)\
    \ min_queue.pop_front();\n        const auto i = min_queue.front();\n        //\
    \ If the best candidate is below INT64_MIN, all candidates for this r are\n  \
    \      // below it and can be skipped; an overflow above INT64_MAX is already\
    \ optimal.\n        if (signed_prefix_detail::difference_less(prefix[r], prefix[i],\
    \ signed_prefix_detail::lo))\n            continue;\n        const auto x = signed_prefix_detail::checked_difference(prefix[r],\
    \ prefix[i]);\n        if (!ans || x > ans->sum || (x == ans->sum && std::tie(i,r)\
    \ < std::tie(ans->left,ans->right)))\n            ans = BoundedLengthSubarray{x,i,r};\n\
    \    }\n    if (!ans) throw std::overflow_error(\"maximum subarray sum below int64\
    \ minimum\");\n    return ans;\n}\n\n} // namespace eez::daily\n#line 7 \"tests/daily_signed_sequence_dp.cpp\"\
    \n#include <cassert>\n#line 11 \"tests/daily_signed_sequence_dp.cpp\"\n#include\
    \ <random>\n#line 14 \"tests/daily_signed_sequence_dp.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\nint main()\
    \ {\n    std::mt19937 rng(202001);\n    for (int z = 0; z < 800; ++z) {\n    \
    \    const auto w = rng()%220;\n        RollbackSubsetSum state(w);\n        std::vector<std::vector<bool>>\
    \ past(1, std::vector<bool>(w+1));\n        past[0][0] = true;\n        for (int\
    \ i = 0; i < 65; ++i) {\n            if (past.size() > 1 && rng()%3 == 0) {\n\
    \                auto x = rng()%past.size();\n                state.rollback(x);\n\
    \                past.resize(x+1);\n            } else {\n                auto\
    \ x = rng()%260;\n                state.push(x);\n                auto expected\
    \ = past.back();\n                for (std::size_t j = x; j <= w; ++j) expected[j]\
    \ = expected[j] || past.back()[j-x];\n                past.push_back(expected);\n\
    \            }\n            assert(state.snapshot() == past.size()-1);\n     \
    \       for (std::size_t j=0;j<=w;++j) assert(state.contains(j) == past.back()[j]);\n\
    \            assert(!state.contains(w+1));\n        }\n    }\n\n    for (int z=0;z<1050;++z)\
    \ {\n        const unsigned n=rng()%12;\n        std::vector<I> a(n);\n      \
    \  for (auto& x:a) x=I(rng()%17)-8;\n        std::vector<I> expected;\n      \
    \  for (unsigned i=0;i<n;++i) {\n            I x=0;\n            for (unsigned\
    \ j=i;j<n;++j) {\n                x+=a[j];\n                expected.push_back(x);\n\
    \            }\n        }\n        std::sort(expected.begin(), expected.end());\n\
    \        SubarraySumIndex idx(a);\n        assert(idx.size()==expected.size());\n\
    \        for (std::size_t i=0;i<expected.size();++i) assert(idx.kth(i)==expected[i]);\n\
    \        assert(!idx.kth(expected.size()));\n        auto low=I(rng()%27)-13,high=I(rng()%27)-13;\n\
    \        if (low>high) std::swap(low,high);\n        assert(idx.count_between(low,high)==U(std::count_if(expected.begin(),expected.end(),[&](I\
    \ x){return low<=x&&x<=high;})));\n        const unsigned k=rng()%(n+2);\n   \
    \     U ways=(!n && !k);\n        if (n && k) for (unsigned mask=0;mask<(1U<<(n-1));++mask)\
    \ {\n            if (unsigned(std::popcount(mask))!=k-1) continue;\n         \
    \   I x=0;\n            bool good=true;\n            for (unsigned i=0;i<n;++i)\
    \ {\n                x+=a[i];\n                if ((mask&(1U<<i)) || i+1==n) {\n\
    \                    good=good && low<=x && x<=high;\n                    x=0;\n\
    \                }\n            }\n            ways+=good;\n        }\n      \
    \  assert(interval_sum_partition_count(a,k,low,high,U(1))==ways);\n        const\
    \ unsigned lo=1+rng()%(n+2),hi=lo+rng()%(n+1);\n        std::optional<std::tuple<I,unsigned,unsigned>>\
    \ best;\n        for (unsigned i=0;i<n;++i) {\n            I x=0;\n          \
    \  for (unsigned j=i;j<n;++j) {\n                x+=a[j];\n                if\
    \ (lo<=j-i+1&&j-i+1<=hi) {\n                    const auto candidate=std::tuple(x,n-i,n-j-1);\n\
    \                    if (!best || *best<candidate) best=candidate;\n         \
    \       }\n            }\n        }\n        auto got=bounded_length_max_subarray(a,lo,hi);\n\
    \        assert(bool(got)==bool(best));\n        if (got) assert(std::make_tuple(got->sum,n-unsigned(got->left),n-unsigned(got->right))==*best);\n\
    \    }\n    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \    const I extreme[]{lo,hi,1}; // the two-element suffix is too large, but its\
    \ prefixes fit\n    assert(interval_sum_partition_count(extreme,2,lo,hi,U(1))==1);\n\
    \    bool hit=false;\n    try { (void)SubarraySumIndex(extreme); } catch(const\
    \ std::overflow_error&) { hit=true; }\n    assert(hit);\n    const I good[]{lo,hi,0};\n\
    \    SubarraySumIndex idx(good);\n    assert(idx.kth(0)==lo && idx.kth(idx.size()-1)==hi);\n\
    \    assert(idx.count_between(lo,hi)==idx.size());\n    const I under[]{hi,lo,-hi,hi};\n\
    \    const auto max=bounded_length_max_subarray(under,2,2);\n    assert(max &&\
    \ max->sum==0 && max->left==2 && max->right==4);\n    const I zero[]{0,0,0};\n\
    \    const auto tie=bounded_length_max_subarray(zero,1,3);\n    assert(tie &&\
    \ tie->left==0 && tie->right==1);\n}\n"
  code: "#include \"../daily/algorithm/SubarraySumIndex.hpp\"\n#include \"../daily/dp/IntervalSumPartitionCount.hpp\"\
    \n#include \"../daily/dp/RollbackSubsetSum.hpp\"\n#include \"../daily/optimization/BoundedLengthMaxSubarray.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <tuple>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing\
    \ U = std::uint64_t;\n\nint main() {\n    std::mt19937 rng(202001);\n    for (int\
    \ z = 0; z < 800; ++z) {\n        const auto w = rng()%220;\n        RollbackSubsetSum\
    \ state(w);\n        std::vector<std::vector<bool>> past(1, std::vector<bool>(w+1));\n\
    \        past[0][0] = true;\n        for (int i = 0; i < 65; ++i) {\n        \
    \    if (past.size() > 1 && rng()%3 == 0) {\n                auto x = rng()%past.size();\n\
    \                state.rollback(x);\n                past.resize(x+1);\n     \
    \       } else {\n                auto x = rng()%260;\n                state.push(x);\n\
    \                auto expected = past.back();\n                for (std::size_t\
    \ j = x; j <= w; ++j) expected[j] = expected[j] || past.back()[j-x];\n       \
    \         past.push_back(expected);\n            }\n            assert(state.snapshot()\
    \ == past.size()-1);\n            for (std::size_t j=0;j<=w;++j) assert(state.contains(j)\
    \ == past.back()[j]);\n            assert(!state.contains(w+1));\n        }\n\
    \    }\n\n    for (int z=0;z<1050;++z) {\n        const unsigned n=rng()%12;\n\
    \        std::vector<I> a(n);\n        for (auto& x:a) x=I(rng()%17)-8;\n    \
    \    std::vector<I> expected;\n        for (unsigned i=0;i<n;++i) {\n        \
    \    I x=0;\n            for (unsigned j=i;j<n;++j) {\n                x+=a[j];\n\
    \                expected.push_back(x);\n            }\n        }\n        std::sort(expected.begin(),\
    \ expected.end());\n        SubarraySumIndex idx(a);\n        assert(idx.size()==expected.size());\n\
    \        for (std::size_t i=0;i<expected.size();++i) assert(idx.kth(i)==expected[i]);\n\
    \        assert(!idx.kth(expected.size()));\n        auto low=I(rng()%27)-13,high=I(rng()%27)-13;\n\
    \        if (low>high) std::swap(low,high);\n        assert(idx.count_between(low,high)==U(std::count_if(expected.begin(),expected.end(),[&](I\
    \ x){return low<=x&&x<=high;})));\n        const unsigned k=rng()%(n+2);\n   \
    \     U ways=(!n && !k);\n        if (n && k) for (unsigned mask=0;mask<(1U<<(n-1));++mask)\
    \ {\n            if (unsigned(std::popcount(mask))!=k-1) continue;\n         \
    \   I x=0;\n            bool good=true;\n            for (unsigned i=0;i<n;++i)\
    \ {\n                x+=a[i];\n                if ((mask&(1U<<i)) || i+1==n) {\n\
    \                    good=good && low<=x && x<=high;\n                    x=0;\n\
    \                }\n            }\n            ways+=good;\n        }\n      \
    \  assert(interval_sum_partition_count(a,k,low,high,U(1))==ways);\n        const\
    \ unsigned lo=1+rng()%(n+2),hi=lo+rng()%(n+1);\n        std::optional<std::tuple<I,unsigned,unsigned>>\
    \ best;\n        for (unsigned i=0;i<n;++i) {\n            I x=0;\n          \
    \  for (unsigned j=i;j<n;++j) {\n                x+=a[j];\n                if\
    \ (lo<=j-i+1&&j-i+1<=hi) {\n                    const auto candidate=std::tuple(x,n-i,n-j-1);\n\
    \                    if (!best || *best<candidate) best=candidate;\n         \
    \       }\n            }\n        }\n        auto got=bounded_length_max_subarray(a,lo,hi);\n\
    \        assert(bool(got)==bool(best));\n        if (got) assert(std::make_tuple(got->sum,n-unsigned(got->left),n-unsigned(got->right))==*best);\n\
    \    }\n    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \    const I extreme[]{lo,hi,1}; // the two-element suffix is too large, but its\
    \ prefixes fit\n    assert(interval_sum_partition_count(extreme,2,lo,hi,U(1))==1);\n\
    \    bool hit=false;\n    try { (void)SubarraySumIndex(extreme); } catch(const\
    \ std::overflow_error&) { hit=true; }\n    assert(hit);\n    const I good[]{lo,hi,0};\n\
    \    SubarraySumIndex idx(good);\n    assert(idx.kth(0)==lo && idx.kth(idx.size()-1)==hi);\n\
    \    assert(idx.count_between(lo,hi)==idx.size());\n    const I under[]{hi,lo,-hi,hi};\n\
    \    const auto max=bounded_length_max_subarray(under,2,2);\n    assert(max &&\
    \ max->sum==0 && max->left==2 && max->right==4);\n    const I zero[]{0,0,0};\n\
    \    const auto tie=bounded_length_max_subarray(zero,1,3);\n    assert(tie &&\
    \ tie->left==0 && tie->right==1);\n}\n"
  dependsOn:
  - daily/algorithm/SubarraySumIndex.hpp
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/dp/IntervalSumPartitionCount.hpp
  - daily/dp/RollbackSubsetSum.hpp
  - daily/optimization/BoundedLengthMaxSubarray.hpp
  isVerificationFile: false
  path: tests/daily_signed_sequence_dp.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_signed_sequence_dp.cpp
layout: document
redirect_from:
- /library/tests/daily_signed_sequence_dp.cpp
- /library/tests/daily_signed_sequence_dp.cpp.html
title: tests/daily_signed_sequence_dp.cpp
---
