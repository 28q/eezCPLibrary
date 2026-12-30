---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AbsoluteFoldZeroPlan.hpp
    title: "\u7D76\u5BFE\u5DEE\u3092\u53D6\u308B\u5168\u4F53\u64CD\u4F5C\u3067\u6574\
      \u6570\u5217\u3092\u3059\u3079\u3066\u96F6\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DuplicatePenaltyPartition.hpp
    title: "\u57FA\u672C\u8CBB\u7528\u3068\u533A\u9593\u5185\u3067\u91CD\u8907\u3059\
      \u308B\u5024\u306E\u5168\u51FA\u73FE\u6570\u306E\u548C\u306B\u3088\u308B\u6700\
      \u5C0F\u5206\u5272\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/GoodSubarrayOverrideIndex.hpp
    title: "\u4EEE\u306E\u4E00\u70B9\u7F6E\u63DB\u5F8C\u306B\u533A\u9593\u5185\u9806\
      \u4F4D\u4EE5\u4E0A\u306E\u5024\u3092\u3082\u3064\u533A\u9593\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeSubsequenceBlockCount.hpp
    title: "\u540C\u8272\u306E\u56FA\u5B9A\u9577\u30D6\u30ED\u30C3\u30AF\u3092\u4E26\
      \u3079\u305F\u6700\u9577\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedJobPeakPartition.hpp
    title: "D \u533A\u9593\u3078\u306E\u5206\u5272\u3067\u533A\u9593\u6700\u5927\u5024\
      \u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ParityFairIntervalErasure.hpp
    title: "\u533A\u9593\u3092\u6D88\u3057\u305F\u5F8C\u306E\u5076\u6570\u4F4D\u7F6E\
      \u548C\u3068\u5947\u6570\u4F4D\u7F6E\u548C\u304C\u7B49\u3057\u304F\u306A\u308B\
      \u524A\u308A\u65B9"
  - icon: ':warning:'
    path: daily/algorithm/PuncturedMaximumSubarray.hpp
    title: "\u533A\u9593\u306E\u4E2D\u304B\u3089\u9AD8\u3005 K \u70B9\u3092\u53D6\u308A\
      \u9664\u3044\u3066\u6B8B\u308B\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RankedBlockSumCuts.hpp
    title: "\u533A\u9593\u756A\u53F7\u3092\u91CD\u307F\u3068\u3059\u308B\u533A\u9593\
      \u548C\u3092\u6700\u5927\u306B\u5206\u5272\u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/AbsoluteFoldZeroPlan.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteFoldZeroPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteFoldZeroPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ absolute_fold_zero_plan(std::vector<int> a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative entry\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return std::vector<int>{};\n  }\n  for\
    \ (int x : a) {\n    if ((x & 1) != (a[0] & 1)) {\n      return std::nullopt;\n\
    \    }\n  }\n  std::vector<int> centers;\n  for (;;) {\n    auto [l, r] = std::minmax_element(a.begin(),\
    \ a.end());\n    if (!*r) {\n      break;\n    }\n    int x = *l + (*r - *l) /\
    \ 2;\n    centers.push_back(x);\n    for (int &v : a) {\n      v = v >= x ? v\
    \ - x : x - v;\n    }\n  }\n  return centers;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/RankedBlockSumCuts.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedBlockSumCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedBlockSumCuts.hpp.html\n\
    #line 6 \"daily/algorithm/RankedBlockSumCuts.hpp\"\n#include <cstdint>\n#line\
    \ 10 \"daily/algorithm/RankedBlockSumCuts.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ RankedSumCutPlan {\n  std::int64_t value;\n  std::vector<int> starts;\n};\n\
    inline RankedSumCutPlan ranked_block_sum_cuts(const std::vector<int> &a) {\n \
    \ if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  L all = 0;\n  for (int x : a) {\n    all += x;\n  }\n  RankedSumCutPlan ans{all,\
    \ {}};\n  if (a.empty()) {\n    return ans;\n  }\n  ans.starts.push_back(0);\n\
    \  L suffix = all;\n  for (int i = 1; i < (int)a.size(); ++i) {\n    suffix -=\
    \ a[i - 1];\n    if (suffix > 0) {\n      if (ans.value > std::numeric_limits<L>::max()\
    \ - suffix) {\n        throw std::overflow_error(\"optimal weighted sum overflows\"\
    );\n      }\n      ans.value += suffix;\n      ans.starts.push_back(i);\n    }\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GoodSubarrayOverrideIndex.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoodSubarrayOverrideIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GoodSubarrayOverrideIndex.hpp.html\n\
    #line 10 \"daily/algorithm/GoodSubarrayOverrideIndex.hpp\"\n\nnamespace eez::daily\
    \ {\nclass GoodSubarrayOverrideIndex {\n  using L = std::int64_t;\n  int n_;\n\
    \  std::size_t cap_ = 1;\n  std::vector<int> v_, pre_, tree_;\n  std::vector<L>\
    \ acc_, tail_;\n  int first(std::size_t p, int l, int r, int after, int z) const\
    \ {\n    if (r <= after || tree_[p] <= z) {\n      return n_;\n    }\n    if (r\
    \ - l == 1) {\n      return l;\n    }\n    int m = l + (r - l) / 2;\n    int x\
    \ = first(2 * p, l, m, after, z);\n    return x != n_ ? x : first(2 * p + 1, m,\
    \ r, after, z);\n  }\n\npublic:\n  explicit GoodSubarrayOverrideIndex(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = (int)a.size();\n    v_.resize(n_);\n    pre_.resize(a.size() + 1);\n    acc_.resize(a.size()\
    \ + 1);\n    tail_.resize(a.size() + 1);\n    while (cap_ < a.size()) {\n    \
    \  cap_ *= 2;\n    }\n    tree_.assign(2 * cap_, 0);\n    for (int i = 0; i <\
    \ n_; ++i) {\n      if (a[i] <= 0) {\n        throw std::invalid_argument(\"nonpositive\
    \ entry\");\n      }\n      v_[i] = std::max(0, i + 1 - a[i]);\n      tree_[cap_\
    \ + i] = v_[i];\n      pre_[i + 1] = std::max(pre_[i], v_[i]);\n      acc_[i +\
    \ 1] = acc_[i] + pre_[i + 1];\n    }\n    for (std::size_t i = cap_; i-- > 1;)\
    \ {\n      tree_[i] = std::max(tree_[2 * i], tree_[2 * i + 1]);\n    }\n    std::vector<int>\
    \ st;\n    for (int i = n_; i-- > 0;) {\n      while (!st.empty() && v_[st.back()]\
    \ <= v_[i]) {\n        st.pop_back();\n      }\n      int j = st.empty() ? n_\
    \ : st.back();\n      tail_[i] = L(j - i) * v_[i] + tail_[j];\n      st.push_back(i);\n\
    \    }\n  }\n  L original() const { return L(n_) * (n_ + 1) / 2 - acc_.back();\
    \ }\n  L with_point(int i, int x) const {\n    if (i < 0 || i >= n_) {\n     \
    \ throw std::out_of_range(\"invalid position\");\n    }\n    if (x <= 0) {\n \
    \     throw std::invalid_argument(\"nonpositive replacement\");\n    }\n    int\
    \ z = std::max(pre_[i], i + 1 - x), j = first(1, 0, (int)cap_, i + 1, z);\n  \
    \  return L(n_) * (n_ + 1) / 2 - acc_[i] - L(j - i) * z - tail_[j];\n  }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/MonochromeSubsequenceBlockCount.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeSubsequenceBlockCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeSubsequenceBlockCount.hpp.html\n\
    #line 8 \"daily/algorithm/MonochromeSubsequenceBlockCount.hpp\"\n#include <map>\n\
    #line 11 \"daily/algorithm/MonochromeSubsequenceBlockCount.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct MonochromeBlocksCount {\n  int length, ways;\n};\ninline\
    \ MonochromeBlocksCount monochrome_subsequence_blocks(const std::vector<int> &a,\
    \ int k,\n                                                           int mod)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0 || mod <= 0) {\n    throw std::invalid_argument(\"nonpositive block length\
    \ or modulus\");\n  }\n  using S = MonochromeBlocksCount;\n  S done{0, 1 % mod};\n\
    \  if (k > (int)a.size()) {\n    return done;\n  }\n  if (k == 1) {\n    return\
    \ {(int)a.size(), 1 % mod};\n  }\n  std::map<int, std::vector<S>> part;\n  auto\
    \ put = [&](S &x, S y) {\n    if (y.length < 0) {\n      return;\n    }\n    if\
    \ (y.length > x.length) {\n      x = y;\n    } else if (y.length == x.length)\
    \ {\n      x.ways = (int)((std::int64_t(x.ways) + y.ways) % mod);\n    }\n  };\n\
    \  for (int c : a) {\n    auto &tab = part[c];\n    S start = done;\n    int old\
    \ = (int)tab.size();\n    if (old == k - 1) {\n      auto closed = tab.back();\n\
    \      if (closed.length >= 0) {\n        ++closed.length;\n        put(done,\
    \ closed);\n      }\n    } else {\n      tab.push_back({-1, 0});\n    }\n    for\
    \ (int j = (int)tab.size() - 1; j >= 1; --j) {\n      auto prev = tab[j - 1];\n\
    \      if (prev.length >= 0) {\n        ++prev.length;\n        put(tab[j], prev);\n\
    \      }\n    }\n    ++start.length;\n    put(tab[0], start);\n  }\n  return done;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ParityFairIntervalErasure.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityFairIntervalErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityFairIntervalErasure.hpp.html\n\
    #line 5 \"daily/algorithm/ParityFairIntervalErasure.hpp\"\n#include <array>\n\
    #line 12 \"daily/algorithm/ParityFairIntervalErasure.hpp\"\n#include <utility>\n\
    #line 14 \"daily/algorithm/ParityFairIntervalErasure.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FairIntervalErasure {\n  std::int64_t count;\n  int single_count;\n\
    \  std::optional<std::pair<int, int>> shortest;\n};\ninline FairIntervalErasure\
    \ parity_fair_interval_erasure(const std::vector<int> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  int n = (int)a.size();\n  std::vector<L> pre(n + 1);\n  for (int i = 0; i <\
    \ n; ++i) {\n    pre[i + 1] = pre[i] + (i % 2 ? -L(a[i]) : L(a[i]));\n  }\n  std::array<std::map<L,\
    \ std::pair<int, int>>, 2> seen;\n  seen[0][0] = {1, 0};\n  FairIntervalErasure\
    \ out{0, 0, std::nullopt};\n  for (int r = 1; r <= n; ++r) {\n    L s = pre[n]\
    \ - pre[r];\n    for (int p = 0; p < 2; ++p) {\n      L need = p == (r & 1) ?\
    \ -s : s;\n      auto it = seen[p].find(need);\n      if (it == seen[p].end())\
    \ {\n        continue;\n      }\n      auto [cnt, l] = it->second;\n      out.count\
    \ += cnt;\n      if (l + 1 == r) {\n        ++out.single_count;\n      }\n   \
    \   if (!out.shortest || r - l < out.shortest->second - out.shortest->first) {\n\
    \        out.shortest = std::pair(l, r);\n      }\n    }\n    auto &v = seen[r\
    \ & 1][pre[r]];\n    ++v.first;\n    v.second = r;\n  }\n  return out;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/PuncturedMaximumSubarray.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PuncturedMaximumSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PuncturedMaximumSubarray.hpp.html\n\
    #line 9 \"daily/algorithm/PuncturedMaximumSubarray.hpp\"\n#include <queue>\n#line\
    \ 13 \"daily/algorithm/PuncturedMaximumSubarray.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PuncturedSubarrayPlan {\n  std::int64_t sum;\n  int left, right;\n\
    \  std::vector<int> erased;\n};\ninline std::optional<PuncturedSubarrayPlan> punctured_maximum_subarray(const\
    \ std::vector<int> &a,\n                                                     \
    \                  int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  int n =\
    \ (int)a.size();\n  if (!n) {\n    return std::nullopt;\n  }\n  k = std::min(k,\
    \ n - 1);\n  using L = std::int64_t;\n  struct S {\n    L val;\n    int l;\n \
    \ };\n  constexpr L neg = std::numeric_limits<L>::min();\n  std::vector<S> d(k\
    \ + 1, {neg, 0}), nxt(k + 1);\n  L best = neg;\n  int holes = k, ll = 0, rr =\
    \ 0;\n  for (int i = 0; i < n; ++i) {\n    for (int j = 0; j <= k; ++j) {\n  \
    \    S take = d[j];\n      if (take.val != neg) {\n        take.val += a[i];\n\
    \      }\n      if (!j && a[i] > take.val) {\n        take = {a[i], i};\n    \
    \  }\n      if (take.val != neg && (take.val > best || (take.val == best && j\
    \ < holes))) {\n        best = take.val;\n        holes = j;\n        ll = take.l;\n\
    \        rr = i + 1;\n      }\n      nxt[j] = take;\n      if (j && d[j - 1].val\
    \ > nxt[j].val) {\n        nxt[j] = d[j - 1];\n      }\n    }\n    d.swap(nxt);\n\
    \  }\n  std::priority_queue<std::pair<int, int>> q;\n  if (holes) {\n    for (int\
    \ i = ll; i < rr; ++i) {\n      q.emplace(a[i], i);\n      if ((int)q.size() >\
    \ holes) {\n        q.pop();\n      }\n    }\n  }\n  std::vector<int> erased;\n\
    \  while (!q.empty()) {\n    erased.push_back(q.top().second);\n    q.pop();\n\
    \  }\n  std::sort(erased.begin(), erased.end());\n  return PuncturedSubarrayPlan{best,\
    \ ll, rr, erased};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedJobPeakPartition.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedJobPeakPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedJobPeakPartition.hpp.html\n\
    #line 12 \"daily/algorithm/OrderedJobPeakPartition.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct JobPeakPartition {\n  std::int64_t cost;\n  std::vector<int> ends;\n\
    };\ninline std::optional<JobPeakPartition> ordered_job_peak_partition(const std::vector<int>\
    \ &a,\n                                                                  int days,\
    \ bool recover = true) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (days < 0) {\n    throw std::invalid_argument(\"\
    negative day count\");\n  }\n  if (days > n || (!days && n)) {\n    return std::nullopt;\n\
    \  }\n  if (!days) {\n    return JobPeakPartition{0, {}};\n  }\n  constexpr L\
    \ inf = std::numeric_limits<L>::max();\n  std::vector<L> prev(n + 1, inf), cur(n\
    \ + 1, inf);\n  prev[0] = 0;\n  std::vector<std::vector<int>> par;\n  if (recover)\
    \ {\n    par.assign(days, std::vector<int>(n + 1));\n  }\n  for (int day = 1;\
    \ day <= days; ++day) {\n    std::fill(cur.begin(), cur.end(), inf);\n    std::vector<int>\
    \ st, origin(n + 1);\n    for (int i = day - 1; i < n; ++i) {\n      if (prev[i]\
    \ != inf) {\n        cur[i + 1] = prev[i] + a[i];\n        origin[i + 1] = i;\n\
    \      }\n      while (!st.empty() && a[st.back()] <= a[i]) {\n        int j =\
    \ st.back();\n        st.pop_back();\n        L c = cur[j + 1] - a[j] + a[i];\n\
    \        if (c < cur[i + 1]) {\n          cur[i + 1] = c;\n          origin[i\
    \ + 1] = origin[j + 1];\n        }\n      }\n      if (!st.empty() && cur[st.back()\
    \ + 1] < cur[i + 1]) {\n        cur[i + 1] = cur[st.back() + 1];\n        origin[i\
    \ + 1] = origin[st.back() + 1];\n      }\n      st.push_back(i);\n    }\n    if\
    \ (recover) {\n      par[day - 1] = std::move(origin);\n    }\n    prev.swap(cur);\n\
    \  }\n  std::vector<int> e;\n  if (recover) {\n    int end = n;\n    for (int\
    \ d = days - 1; d >= 0; --d) {\n      e.push_back(end);\n      end = par[d][end];\n\
    \    }\n    std::reverse(e.begin(), e.end());\n  }\n  return JobPeakPartition{prev[n],\
    \ e};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DuplicatePenaltyPartition.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DuplicatePenaltyPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DuplicatePenaltyPartition.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t leaves(std::size_t\
    \ n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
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
    } // namespace eez::daily\n#line 5 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n\nnamespace eez::daily {\n\n// compose(newer, older) applies older first, then\
    \ newer.\ntemplate<class S, class F, class Op, class Mapping, class Compose>\n\
    class LazySegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n\
    \    [[no_unique_address]] Op op_;\n    [[no_unique_address]] Mapping map_;\n\
    \    [[no_unique_address]] Compose compose_;\n    std::vector<S> tree_;\n    std::vector<std::optional<F>>\
    \ lazy_;\n\n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]);\
    \ }\n    void cover(I k, const F& f) {\n        tree_[k] = map_(f, tree_[k]);\n\
    \        if (k < base_) {\n            if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n\
    \            else lazy_[k] = f;\n        }\n    }\n    void push(I k) {\n    \
    \    if (!lazy_[k]) return;\n        cover(2 * k, *lazy_[k]);\n        cover(2\
    \ * k + 1, *lazy_[k]);\n        lazy_[k].reset();\n    }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"lazy segment\
    \ tree range\");\n    }\n    void edit(I k, I a, I b, I l, I r, const F& f) {\n\
    \        if (r <= a || b <= l) return;\n        if (l <= a && b <= r) { cover(k,\
    \ f); return; }\n        push(k);\n        const I m = a + (b - a) / 2;\n    \
    \    edit(2 * k, a, m, l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n  \
    \      pull(k);\n    }\n    S query(I k, I a, I b, I l, I r) {\n        if (r\
    \ <= a || b <= l) return identity_;\n        if (l <= a && b <= r) return tree_[k];\n\
    \        push(k);\n        const I m = a + (b - a) / 2;\n        S left = query(2\
    \ * k, a, m, l, r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n\
    \    }\n    I leaf(I i) {\n        for (I k = 1, a = 0, b = base_; k < base_;)\
    \ {\n            push(k);\n            const I m = a + (b - a) / 2;\n        \
    \    if (i < m) { k *= 2; b = m; }\n            else { k = 2 * k + 1; a = m; }\n\
    \        }\n        return base_ + i;\n    }\n    template<bool Forward, class\
    \ Pred>\n    std::optional<I> search(I k, I a, I b, I cut, S& acc, const Pred&\
    \ ok) {\n        if constexpr (Forward) { if (b <= cut || a >= n_) return std::nullopt;\
    \ }\n        else { if (a >= cut) return std::nullopt; }\n        if ((Forward\
    \ && cut <= a && b <= n_) || (!Forward && b <= cut)) {\n            S next = Forward\
    \ ? op_(acc, tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc\
    \ = std::move(next); return std::nullopt; }\n            if (b - a == 1) return\
    \ Forward ? a : b;\n        }\n        push(k);\n        const I m = a + (b -\
    \ a) / 2;\n        if constexpr (Forward) {\n            if (auto z = search<true>(2\
    \ * k, a, m, cut, acc, ok)) return z;\n            return search<true>(2 * k +\
    \ 1, m, b, cut, acc, ok);\n        } else {\n            if (auto z = search<false>(2\
    \ * k + 1, m, b, cut, acc, ok)) return z;\n            return search<false>(2\
    \ * k, a, m, cut, acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I\
    \ n, S identity, Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
    \ identity_(std::move(identity)),\n          op_(std::move(op)), map_(std::move(mapping)),\
    \ compose_(std::move(compose)),\n          tree_(2 * base_, identity_), lazy_(base_)\
    \ {}\n    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose)\n        : LazySegmentTree(a.size(), std::move(identity), std::move(op),\n\
    \                          std::move(mapping), std::move(compose)) {\n       \
    \ for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n        for\
    \ (I k = base_; --k;) pull(k);\n    }\n    I size() const noexcept { return n_;\
    \ }\n    S get(I i) {\n        if (i >= n_) throw std::out_of_range(\"lazy segment\
    \ tree index\");\n        return tree_[leaf(i)];\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\"\
    );\n        I k = leaf(i);\n        tree_[k] = std::move(value);\n        while\
    \ (k >>= 1) pull(k);\n    }\n    void apply(I l, I r, const F& f) { check(l, r);\
    \ if (l != r) edit(1, 0, base_, l, r, f); }\n    void apply(I i, const F& f) {\n\
    \        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\");\n\
    \        apply(i, i + 1, f);\n    }\n    S fold(I l, I r) { check(l, r); return\
    \ l == r ? identity_ : query(1, 0, base_, l, r); }\n    S all_fold() const { return\
    \ tree_[1]; }\n    template<class Pred>\n    I max_right(I l, Pred ok) {\n   \
    \     check(l, n_);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    lazy segment tree predicate\");\n        S acc = identity_;\n        return search<true>(1,\
    \ 0, base_, l, acc, ok).value_or(n_);\n    }\n    template<class Pred>\n    I\
    \ min_left(I r, Pred ok) {\n        check(0, r);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"lazy segment tree predicate\");\n        S acc\
    \ = identity_;\n        return search<false>(1, 0, base_, r, acc, ok).value_or(0);\n\
    \    }\n};\n\n\ntemplate<class F, class S, class Op, class Mapping, class Compose>\n\
    auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose) {\n    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a),\
    \ std::move(identity),\n        std::move(op), std::move(mapping), std::move(compose));\n\
    }\n\n} // namespace eez::daily\n#line 13 \"daily/algorithm/DuplicatePenaltyPartition.hpp\"\
    \n\nnamespace eez::daily {\nstruct DuplicatePartitionPlan {\n  std::int64_t cost;\n\
    \  std::vector<int> ends;\n};\ninline DuplicatePartitionPlan duplicate_penalty_partition(const\
    \ std::vector<int> &a, int base) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (base\
    \ < 0) {\n    throw std::invalid_argument(\"negative base fee\");\n  }\n  using\
    \ L = std::int64_t;\n  using E = std::pair<L, int>;\n  int n = (int)a.size();\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  constexpr L inf = std::numeric_limits<L>::max();\n\
    \  auto op = [](E x, E y) { return std::min(x, y); };\n  auto inc = [](int w,\
    \ E x) {\n    if (x.first != std::numeric_limits<L>::max()) {\n      x.first +=\
    \ w;\n    }\n    return x;\n  };\n  auto plus = [](int x, int y) { return x +\
    \ y; };\n  auto seg = make_lazy_segment_tree<int>(std::vector<E>(n, {inf, 0}),\
    \ E{inf, 0}, op, inc, plus);\n  std::map<int, std::pair<int, int>> ends;\n  std::vector<int>\
    \ par(n + 1);\n  L prev = 0;\n  for (int i = 0; i < n; ++i) {\n    seg.set(i,\
    \ {prev + base, i});\n    auto [it, fresh] = ends.try_emplace(a[i], -1, -1);\n\
    \    (void)fresh;\n    auto [q, p] = it->second;\n    if (q >= 0) {\n      seg.apply(0,\
    \ q + 1, 1);\n    }\n    if (p >= 0) {\n      seg.apply(q + 1, p + 1, 2);\n  \
    \  }\n    auto [val, l] = seg.all_fold();\n    prev = val;\n    par[i + 1] = l;\n\
    \    it->second = {p, i};\n  }\n  std::vector<int> out;\n  for (int i = n; i;\
    \ i = par[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return {prev, out};\n}\n} // namespace eez::daily\n#line 10 \"tests/sequence_transforms/range2_14.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #line 15 \"tests/sequence_transforms/range2_14.cpp\"\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static bool fold(V s) {\n  std::queue<V> q;\n  std::set<V> known;\n  std::sort(s.begin(),\
    \ s.end());\n  q.push(s);\n  known.insert(s);\n  while (!q.empty()) {\n    auto\
    \ v = q.front();\n    q.pop();\n    if (v.empty() || !v.back()) {\n      return\
    \ true;\n    }\n    for (int i = 0; i <= v.back(); ++i) {\n      auto a = v;\n\
    \      for (int &x : a) {\n        x = std::abs(x - i);\n      }\n      std::sort(a.begin(),\
    \ a.end());\n      if (known.insert(a).second) {\n        q.push(a);\n      }\n\
    \    }\n  }\n  return false;\n}\nstatic L good(const V &a) {\n  L s = 0;\n  for\
    \ (int l = 0; l < (int)a.size(); ++l) {\n    bool ok = true;\n    for (int r =\
    \ l; r < (int)a.size(); ++r) {\n      ok &= a[r] >= r - l + 1;\n      s += ok;\n\
    \    }\n  }\n  return s;\n}\nstatic L duplicate(const V &a, int l, int r, int\
    \ price) {\n  std::map<int, int> ct;\n  for (int i = l; i < r; ++i) {\n    ++ct[a[i]];\n\
    \  }\n  L s = price;\n  for (auto [x, n] : ct) {\n    (void)x;\n    if (n >= 2)\
    \ {\n      s += n;\n    }\n  }\n  return s;\n}\nint main() {\n  std::mt19937 g(1405921);\n\
    \  int cnt = 0;\n  for (int i = 0; i < 7; ++i) {\n    for (int j = 0; j < 7; ++j)\
    \ {\n      for (int k = 0; k < 7; ++k) {\n        V a{i, j, k};\n        auto\
    \ p = absolute_fold_zero_plan(a);\n        assert(bool(p) == fold(a));\n     \
    \   if (p) {\n          for (int x : *p) {\n            for (int &y : a) {\n \
    \             y = std::abs(y - x);\n            }\n          }\n          assert((a\
    \ == V(3, 0)) && p->size() <= 32);\n        }\n        ++cnt;\n      }\n    }\n\
    \  }\n  for (int rep = 0; rep < 480; ++rep) {\n    int n = g() % 9;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n    int fee = g()\
    \ % 6;\n    L ranked = n ? LLONG_MIN : 0, policy = n ? LLONG_MAX : 0;\n    std::vector<L>\
    \ byday(n + 1, LLONG_MAX);\n    if (!n) {\n      byday[0] = 0;\n    }\n    if\
    \ (n) {\n      for (int mask = 0; mask < (1 << (n - 1)); ++mask) {\n        int\
    \ j = 0, days = 0;\n        L rs = 0, jobs = 0, ds = 0;\n        for (int i =\
    \ 0; i < n; ++i) {\n          if (i + 1 == n || (mask >> i & 1)) {\n         \
    \   ++days;\n            rs += days * std::accumulate(a.begin() + j, a.begin()\
    \ + i + 1, L(0));\n            jobs += *std::max_element(a.begin() + j, a.begin()\
    \ + i + 1);\n            ds += duplicate(a, j, i + 1, fee);\n            j = i\
    \ + 1;\n          }\n        }\n        ranked = std::max(ranked, rs);\n     \
    \   byday[days] = std::min(byday[days], jobs);\n        policy = std::min(policy,\
    \ ds);\n      }\n    }\n    auto rc = ranked_block_sum_cuts(a);\n    assert(rc.value\
    \ == ranked);\n    if (n) {\n      assert(!rc.starts.empty() && rc.starts[0] ==\
    \ 0);\n      L replay = 0;\n      auto ss = rc.starts;\n      ss.push_back(n);\n\
    \      for (int j = 1; j < (int)ss.size(); ++j) {\n        assert(ss[j - 1] <\
    \ ss[j]);\n        replay += j * std::accumulate(a.begin() + ss[j - 1], a.begin()\
    \ + ss[j], L(0));\n      }\n      assert(replay == ranked);\n    }\n    ++cnt;\n\
    \    auto dup = duplicate_penalty_partition(a, fee);\n    assert(dup.cost == policy);\n\
    \    int l = 0;\n    L c = 0;\n    for (int r : dup.ends) {\n      assert(l <\
    \ r && r <= n);\n      c += duplicate(a, l, r, fee);\n      l = r;\n    }\n  \
    \  assert(l == n && c == policy);\n    ++cnt;\n    for (int d = 0; d <= n + 1;\
    \ ++d) {\n      auto p = ordered_job_peak_partition(a, d), q = ordered_job_peak_partition(a,\
    \ d, false);\n      bool ok = d <= n && byday[d] != LLONG_MAX;\n      assert(bool(p)\
    \ == ok && bool(q) == ok);\n      if (p) {\n        assert(p->cost == byday[d]\
    \ && q->cost == p->cost && q->ends.empty() &&\n               (int)p->ends.size()\
    \ == d);\n        int l2 = 0;\n        L s = 0;\n        for (int end : p->ends)\
    \ {\n          assert(l2 < end && end <= n);\n          s += *std::max_element(a.begin()\
    \ + l2, a.begin() + end);\n          l2 = end;\n        }\n        assert(l2 ==\
    \ n && s == p->cost);\n      }\n      ++cnt;\n    }\n    V positive(n);\n    for\
    \ (int &x : positive) {\n      x = 1 + g() % std::max(1, n + 1);\n    }\n    GoodSubarrayOverrideIndex\
    \ ix(positive);\n    assert(ix.original() == good(positive));\n    ++cnt;\n  \
    \  for (int i = 0; i < n; ++i) {\n      int old = positive[i];\n      for (int\
    \ v = 1; v <= n + 1; ++v) {\n        positive[i] = v;\n        assert(ix.with_point(i,\
    \ v) == good(positive));\n        ++cnt;\n      }\n      positive[i] = old;\n\
    \    }\n    for (int width = 1; width <= n + 1; ++width) {\n      int len = 0,\
    \ count = 0, mod = 1 + g() % 10;\n      for (int mask = 0; mask < (1 << n); ++mask)\
    \ {\n        V w;\n        for (int i = 0; i < n; ++i) {\n          if (mask >>\
    \ i & 1) {\n            w.push_back(a[i]);\n          }\n        }\n        if\
    \ ((int)w.size() % width) {\n          continue;\n        }\n        bool ok =\
    \ true;\n        for (int i = 0; i < (int)w.size(); ++i) {\n          ok &= w[i]\
    \ == w[i - i % width];\n        }\n        if (ok && ((int)w.size() >= len)) {\n\
    \          if ((int)w.size() > len) {\n            len = (int)w.size();\n    \
    \        count = 0;\n          }\n          ++count;\n        }\n      }\n   \
    \   auto p = monochrome_subsequence_blocks(a, width, mod);\n      assert(p.length\
    \ == len && p.ways == count % mod);\n      ++cnt;\n    }\n    auto f = parity_fair_interval_erasure(a);\n\
    \    L ways = 0;\n    int one = 0, shortest = INT_MAX;\n    for (int lo = 0; lo\
    \ < n; ++lo) {\n      for (int r = lo + 1; r <= n; ++r) {\n        V b;\n    \
    \    for (int j = 0; j < n; ++j) {\n          if (j < lo || j >= r) {\n      \
    \      b.push_back(a[j]);\n          }\n        }\n        L delta = 0;\n    \
    \    for (int j = 0; j < (int)b.size(); ++j) {\n          delta += j % 2 ? -L(b[j])\
    \ : L(b[j]);\n        }\n        if (!delta) {\n          ++ways;\n          one\
    \ += lo + 1 == r;\n          shortest = std::min(shortest, r - lo);\n        }\n\
    \        if (f.shortest == std::make_optional(std::pair(lo, r))) {\n         \
    \ assert(!delta);\n        }\n      }\n    }\n    assert(f.count == ways && f.single_count\
    \ == one && bool(f.shortest) == (ways > 0));\n    if (f.shortest) {\n      assert(f.shortest->second\
    \ - f.shortest->first == shortest);\n    }\n    ++cnt;\n    for (int budget =\
    \ 0; budget <= std::min(4, n); ++budget) {\n      auto p = punctured_maximum_subarray(a,\
    \ budget);\n      if (!n) {\n        assert(!p);\n        ++cnt;\n        continue;\n\
    \      }\n      L best = LLONG_MIN;\n      int holes = INT_MAX;\n      for (int\
    \ lo = 0; lo < n; ++lo) {\n        for (int r = lo + 1; r <= n; ++r) {\n     \
    \     int w = r - lo;\n          for (unsigned mask = 1; mask < (1u << w); ++mask)\
    \ {\n            int d = w - std::popcount(mask);\n            if (d > budget)\
    \ {\n              continue;\n            }\n            L value = 0;\n      \
    \      for (int j = 0; j < w; ++j) {\n              if (mask >> j & 1) {\n   \
    \             value += a[lo + j];\n              }\n            }\n          \
    \  if (value > best) {\n              best = value;\n              holes = d;\n\
    \            } else if (value == best) {\n              holes = std::min(holes,\
    \ d);\n            }\n          }\n        }\n      }\n      assert(p && p->sum\
    \ == best && (int)p->erased.size() == holes);\n      auto check = std::accumulate(a.begin()\
    \ + p->left, a.begin() + p->right, L(0));\n      assert(std::is_sorted(p->erased.begin(),\
    \ p->erased.end()));\n      for (int j : p->erased) {\n        assert(j >= p->left\
    \ && j < p->right);\n        check -= a[j];\n      }\n      assert(check == best);\n\
    \      ++cnt;\n    }\n  }\n  assert(absolute_fold_zero_plan({INT_MAX, 1}).value().size()\
    \ <= 32);\n  bool overflow = false;\n  try {\n    ranked_block_sum_cuts(V(100000,\
    \ INT_MAX));\n  } catch (const std::overflow_error &) {\n    overflow = true;\n\
    \  }\n  assert(overflow);\n  assert(ordered_job_peak_partition({INT_MIN, INT_MAX},\
    \ 2)->cost == -1);\n  assert((duplicate_penalty_partition({7, 7, 7, 7}, INT_MAX).cost\
    \ == L(INT_MAX) + 4));\n  cnt += 4;\n  std::cout << cnt << \" range edit 14 oracle\
    \ comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/AbsoluteFoldZeroPlan.hpp\"\n#include \"daily/algorithm/RankedBlockSumCuts.hpp\"\
    \n#include \"daily/algorithm/GoodSubarrayOverrideIndex.hpp\"\n#include \"daily/algorithm/MonochromeSubsequenceBlockCount.hpp\"\
    \n#include \"daily/algorithm/ParityFairIntervalErasure.hpp\"\n#include \"daily/algorithm/PuncturedMaximumSubarray.hpp\"\
    \n#include \"daily/algorithm/OrderedJobPeakPartition.hpp\"\n#include \"daily/algorithm/DuplicatePenaltyPartition.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <numeric>\n#include <queue>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    static bool fold(V s) {\n  std::queue<V> q;\n  std::set<V> known;\n  std::sort(s.begin(),\
    \ s.end());\n  q.push(s);\n  known.insert(s);\n  while (!q.empty()) {\n    auto\
    \ v = q.front();\n    q.pop();\n    if (v.empty() || !v.back()) {\n      return\
    \ true;\n    }\n    for (int i = 0; i <= v.back(); ++i) {\n      auto a = v;\n\
    \      for (int &x : a) {\n        x = std::abs(x - i);\n      }\n      std::sort(a.begin(),\
    \ a.end());\n      if (known.insert(a).second) {\n        q.push(a);\n      }\n\
    \    }\n  }\n  return false;\n}\nstatic L good(const V &a) {\n  L s = 0;\n  for\
    \ (int l = 0; l < (int)a.size(); ++l) {\n    bool ok = true;\n    for (int r =\
    \ l; r < (int)a.size(); ++r) {\n      ok &= a[r] >= r - l + 1;\n      s += ok;\n\
    \    }\n  }\n  return s;\n}\nstatic L duplicate(const V &a, int l, int r, int\
    \ price) {\n  std::map<int, int> ct;\n  for (int i = l; i < r; ++i) {\n    ++ct[a[i]];\n\
    \  }\n  L s = price;\n  for (auto [x, n] : ct) {\n    (void)x;\n    if (n >= 2)\
    \ {\n      s += n;\n    }\n  }\n  return s;\n}\nint main() {\n  std::mt19937 g(1405921);\n\
    \  int cnt = 0;\n  for (int i = 0; i < 7; ++i) {\n    for (int j = 0; j < 7; ++j)\
    \ {\n      for (int k = 0; k < 7; ++k) {\n        V a{i, j, k};\n        auto\
    \ p = absolute_fold_zero_plan(a);\n        assert(bool(p) == fold(a));\n     \
    \   if (p) {\n          for (int x : *p) {\n            for (int &y : a) {\n \
    \             y = std::abs(y - x);\n            }\n          }\n          assert((a\
    \ == V(3, 0)) && p->size() <= 32);\n        }\n        ++cnt;\n      }\n    }\n\
    \  }\n  for (int rep = 0; rep < 480; ++rep) {\n    int n = g() % 9;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = int(g() % 9) - 4;\n    }\n    int fee = g()\
    \ % 6;\n    L ranked = n ? LLONG_MIN : 0, policy = n ? LLONG_MAX : 0;\n    std::vector<L>\
    \ byday(n + 1, LLONG_MAX);\n    if (!n) {\n      byday[0] = 0;\n    }\n    if\
    \ (n) {\n      for (int mask = 0; mask < (1 << (n - 1)); ++mask) {\n        int\
    \ j = 0, days = 0;\n        L rs = 0, jobs = 0, ds = 0;\n        for (int i =\
    \ 0; i < n; ++i) {\n          if (i + 1 == n || (mask >> i & 1)) {\n         \
    \   ++days;\n            rs += days * std::accumulate(a.begin() + j, a.begin()\
    \ + i + 1, L(0));\n            jobs += *std::max_element(a.begin() + j, a.begin()\
    \ + i + 1);\n            ds += duplicate(a, j, i + 1, fee);\n            j = i\
    \ + 1;\n          }\n        }\n        ranked = std::max(ranked, rs);\n     \
    \   byday[days] = std::min(byday[days], jobs);\n        policy = std::min(policy,\
    \ ds);\n      }\n    }\n    auto rc = ranked_block_sum_cuts(a);\n    assert(rc.value\
    \ == ranked);\n    if (n) {\n      assert(!rc.starts.empty() && rc.starts[0] ==\
    \ 0);\n      L replay = 0;\n      auto ss = rc.starts;\n      ss.push_back(n);\n\
    \      for (int j = 1; j < (int)ss.size(); ++j) {\n        assert(ss[j - 1] <\
    \ ss[j]);\n        replay += j * std::accumulate(a.begin() + ss[j - 1], a.begin()\
    \ + ss[j], L(0));\n      }\n      assert(replay == ranked);\n    }\n    ++cnt;\n\
    \    auto dup = duplicate_penalty_partition(a, fee);\n    assert(dup.cost == policy);\n\
    \    int l = 0;\n    L c = 0;\n    for (int r : dup.ends) {\n      assert(l <\
    \ r && r <= n);\n      c += duplicate(a, l, r, fee);\n      l = r;\n    }\n  \
    \  assert(l == n && c == policy);\n    ++cnt;\n    for (int d = 0; d <= n + 1;\
    \ ++d) {\n      auto p = ordered_job_peak_partition(a, d), q = ordered_job_peak_partition(a,\
    \ d, false);\n      bool ok = d <= n && byday[d] != LLONG_MAX;\n      assert(bool(p)\
    \ == ok && bool(q) == ok);\n      if (p) {\n        assert(p->cost == byday[d]\
    \ && q->cost == p->cost && q->ends.empty() &&\n               (int)p->ends.size()\
    \ == d);\n        int l2 = 0;\n        L s = 0;\n        for (int end : p->ends)\
    \ {\n          assert(l2 < end && end <= n);\n          s += *std::max_element(a.begin()\
    \ + l2, a.begin() + end);\n          l2 = end;\n        }\n        assert(l2 ==\
    \ n && s == p->cost);\n      }\n      ++cnt;\n    }\n    V positive(n);\n    for\
    \ (int &x : positive) {\n      x = 1 + g() % std::max(1, n + 1);\n    }\n    GoodSubarrayOverrideIndex\
    \ ix(positive);\n    assert(ix.original() == good(positive));\n    ++cnt;\n  \
    \  for (int i = 0; i < n; ++i) {\n      int old = positive[i];\n      for (int\
    \ v = 1; v <= n + 1; ++v) {\n        positive[i] = v;\n        assert(ix.with_point(i,\
    \ v) == good(positive));\n        ++cnt;\n      }\n      positive[i] = old;\n\
    \    }\n    for (int width = 1; width <= n + 1; ++width) {\n      int len = 0,\
    \ count = 0, mod = 1 + g() % 10;\n      for (int mask = 0; mask < (1 << n); ++mask)\
    \ {\n        V w;\n        for (int i = 0; i < n; ++i) {\n          if (mask >>\
    \ i & 1) {\n            w.push_back(a[i]);\n          }\n        }\n        if\
    \ ((int)w.size() % width) {\n          continue;\n        }\n        bool ok =\
    \ true;\n        for (int i = 0; i < (int)w.size(); ++i) {\n          ok &= w[i]\
    \ == w[i - i % width];\n        }\n        if (ok && ((int)w.size() >= len)) {\n\
    \          if ((int)w.size() > len) {\n            len = (int)w.size();\n    \
    \        count = 0;\n          }\n          ++count;\n        }\n      }\n   \
    \   auto p = monochrome_subsequence_blocks(a, width, mod);\n      assert(p.length\
    \ == len && p.ways == count % mod);\n      ++cnt;\n    }\n    auto f = parity_fair_interval_erasure(a);\n\
    \    L ways = 0;\n    int one = 0, shortest = INT_MAX;\n    for (int lo = 0; lo\
    \ < n; ++lo) {\n      for (int r = lo + 1; r <= n; ++r) {\n        V b;\n    \
    \    for (int j = 0; j < n; ++j) {\n          if (j < lo || j >= r) {\n      \
    \      b.push_back(a[j]);\n          }\n        }\n        L delta = 0;\n    \
    \    for (int j = 0; j < (int)b.size(); ++j) {\n          delta += j % 2 ? -L(b[j])\
    \ : L(b[j]);\n        }\n        if (!delta) {\n          ++ways;\n          one\
    \ += lo + 1 == r;\n          shortest = std::min(shortest, r - lo);\n        }\n\
    \        if (f.shortest == std::make_optional(std::pair(lo, r))) {\n         \
    \ assert(!delta);\n        }\n      }\n    }\n    assert(f.count == ways && f.single_count\
    \ == one && bool(f.shortest) == (ways > 0));\n    if (f.shortest) {\n      assert(f.shortest->second\
    \ - f.shortest->first == shortest);\n    }\n    ++cnt;\n    for (int budget =\
    \ 0; budget <= std::min(4, n); ++budget) {\n      auto p = punctured_maximum_subarray(a,\
    \ budget);\n      if (!n) {\n        assert(!p);\n        ++cnt;\n        continue;\n\
    \      }\n      L best = LLONG_MIN;\n      int holes = INT_MAX;\n      for (int\
    \ lo = 0; lo < n; ++lo) {\n        for (int r = lo + 1; r <= n; ++r) {\n     \
    \     int w = r - lo;\n          for (unsigned mask = 1; mask < (1u << w); ++mask)\
    \ {\n            int d = w - std::popcount(mask);\n            if (d > budget)\
    \ {\n              continue;\n            }\n            L value = 0;\n      \
    \      for (int j = 0; j < w; ++j) {\n              if (mask >> j & 1) {\n   \
    \             value += a[lo + j];\n              }\n            }\n          \
    \  if (value > best) {\n              best = value;\n              holes = d;\n\
    \            } else if (value == best) {\n              holes = std::min(holes,\
    \ d);\n            }\n          }\n        }\n      }\n      assert(p && p->sum\
    \ == best && (int)p->erased.size() == holes);\n      auto check = std::accumulate(a.begin()\
    \ + p->left, a.begin() + p->right, L(0));\n      assert(std::is_sorted(p->erased.begin(),\
    \ p->erased.end()));\n      for (int j : p->erased) {\n        assert(j >= p->left\
    \ && j < p->right);\n        check -= a[j];\n      }\n      assert(check == best);\n\
    \      ++cnt;\n    }\n  }\n  assert(absolute_fold_zero_plan({INT_MAX, 1}).value().size()\
    \ <= 32);\n  bool overflow = false;\n  try {\n    ranked_block_sum_cuts(V(100000,\
    \ INT_MAX));\n  } catch (const std::overflow_error &) {\n    overflow = true;\n\
    \  }\n  assert(overflow);\n  assert(ordered_job_peak_partition({INT_MIN, INT_MAX},\
    \ 2)->cost == -1);\n  assert((duplicate_penalty_partition({7, 7, 7, 7}, INT_MAX).cost\
    \ == L(INT_MAX) + 4));\n  cnt += 4;\n  std::cout << cnt << \" range edit 14 oracle\
    \ comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AbsoluteFoldZeroPlan.hpp
  - daily/algorithm/RankedBlockSumCuts.hpp
  - daily/algorithm/GoodSubarrayOverrideIndex.hpp
  - daily/algorithm/MonochromeSubsequenceBlockCount.hpp
  - daily/algorithm/ParityFairIntervalErasure.hpp
  - daily/algorithm/PuncturedMaximumSubarray.hpp
  - daily/algorithm/OrderedJobPeakPartition.hpp
  - daily/algorithm/DuplicatePenaltyPartition.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_14.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_14.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_14.cpp
- /library/tests/sequence_transforms/range2_14.cpp.html
title: tests/sequence_transforms/range2_14.cpp
---
