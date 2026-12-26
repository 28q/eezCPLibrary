---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentAndMergeMinimumOr.hpp
    title: "\u96A3\u63A5AND\u7E2E\u7D04\u3067\u6B8B\u308B\u5217\u306EOR\u3092\u6700\
      \u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AdjacentEqualShiftOrdering.hpp
    title: "\u96A3\u63A5\u3059\u308B\u4E8C\u70B9\u306E\u540C\u91CF\u5897\u6E1B\u3067\
      \u975E\u6E1B\u5C11\u5217\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CircularStaircaseAdditions.hpp
    title: "\u5186\u74B0\u306B\u968E\u6BB5\u72B6\u306E\u52A0\u7B97\u3092\u91CD\u306D\
      \u3066\u76EE\u6A19\u5217\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DeletedComponentSums.hpp
    title: "\u70B9\u3092\u9806\u306B\u6D88\u3057\u305F\u3042\u3068\u306B\u6B8B\u308B\
      \u9023\u7D50\u533A\u9593\u306E\u6700\u5927\u7DCF\u548C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedWindowAddSubrangeIndex.hpp
    title: "\u6307\u5B9A\u533A\u9593\u306E\u5185\u5074\u3060\u3051\u3067\u56FA\u5B9A\
      \u5E45\u52A0\u7B97\u3057\u3066\u76EE\u6A19\u306B\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LastPrefixSumsMonotoneFill.hpp
    title: "\u672B\u5C3E\u5074\u306E\u7D2F\u7A4D\u548C\u3092\u6307\u5B9A\u3057\u3066\
      \u975E\u6E1B\u5C11\u5217\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LeftwardTransferPeak.hpp
    title: "\u5728\u5EAB\u3092\u5DE6\u96A3\u3078\u9001\u3063\u3066\u6700\u7D42\u6700\
      \u5927\u5024\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicSubsequencePadding.hpp
    title: "\u6574\u6570\u3092\u633F\u5165\u3057\u3066\u56FA\u5B9A\u5E45\u306E\u7A93\
      \u548C\u304C\u7B49\u3057\u3044\u5217\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoEndedCandidateRemovals.hpp
    title: "\u4E21\u7AEF\u304B\u3089\u898B\u3048\u308B\u5019\u88DC\u306E\u6700\u5B89\
      \u70B9\u3092\u9806\u306B\u53D6\u308A\u9664\u304F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CircularStaircaseAdditions.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularStaircaseAdditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularStaircaseAdditions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Place (1,2,...,N) starting at any position, wrapping. Each count is forced.\n\
    inline std::optional<std::vector<std::int64_t>>\ncircular_staircase_additions(const\
    \ std::vector<int> &p, const std::vector<int> &q) {\n  if (p.size() != q.size())\
    \ {\n    throw std::invalid_argument(\"lengths differ\");\n  }\n  if (p.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many values\");\n  }\n  const int n = static_cast<int>(p.size());\n\
    \  if (!n) {\n    return std::vector<std::int64_t>{};\n  }\n  std::vector<std::int64_t>\
    \ d(n), out(n);\n  std::int64_t sum = 0;\n  for (int i = 0; i < n; ++i) {\n  \
    \  d[i] = std::int64_t(q[i]) - p[i];\n    if (d[i] < 0) {\n      return std::nullopt;\n\
    \    }\n    sum += d[i];\n  }\n  const auto volume = std::int64_t(n) * (n + 1)\
    \ / 2;\n  if (sum % volume) {\n    return std::nullopt;\n  }\n  const auto moves\
    \ = sum / volume;\n  for (int i = 0; i < n; ++i) {\n    const auto z = moves -\
    \ (d[i] - d[i ? i - 1 : n - 1]);\n    if (z < 0 || z % n) {\n      return std::nullopt;\n\
    \    }\n    out[i] = z / n;\n  }\n  return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/FixedWindowAddSubrangeIndex.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWindowAddSubrangeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWindowAddSubrangeIndex.hpp.html\n\
    #include <algorithm>\n#line 10 \"daily/algorithm/FixedWindowAddSubrangeIndex.hpp\"\
    \n\nnamespace eez::daily {\n// p and q are fixed; a query may only add to width-k\
    \ windows contained in [l,r).\nclass FixedWindowAddSubrangeIndex {\n  int n_,\
    \ k_;\n  std::vector<std::int64_t> total_;\n\npublic:\n  FixedWindowAddSubrangeIndex(const\
    \ std::vector<int> &p, const std::vector<int> &q, int k)\n      : n_(0), k_(k)\
    \ {\n    if (p.size() != q.size() || k <= 0) {\n      throw std::invalid_argument(\"\
    invalid window input\");\n    }\n    if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"too many values\");\n    }\n    n_\
    \ = static_cast<int>(p.size());\n    total_.resize(p.size());\n    for (int i\
    \ = 0; i < n_; ++i) {\n      total_[i] = std::int64_t(q[i]) - p[i] + (i >= k ?\
    \ total_[i - k] : 0);\n    }\n  }\n  bool reachable(int l, int r) const {\n  \
    \  if (l < 0 || r < l || r > n_) {\n      throw std::out_of_range(\"bad subrange\"\
    );\n    }\n    if (l == r) {\n      return true;\n    }\n    // Sum each residue\
    \ inside [l,r); missing residues have sum zero.\n    std::int64_t ref = 0;\n \
    \   for (int j = 0; j < std::min(k_, r - l); ++j) {\n      int first = l + j;\n\
    \      int last = first + (r - 1 - first) / k_ * k_;\n      auto sum = total_[last]\
    \ - (first >= k_ ? total_[first - k_] : 0);\n      if (j == 0) {\n        ref\
    \ = sum;\n      } else if (sum != ref) {\n        return false;\n      }\n   \
    \ }\n    return r - l >= k_ || ref == 0;\n  }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/AdjacentAndMergeMinimumOr.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentAndMergeMinimumOr.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentAndMergeMinimumOr.hpp.html\n\
    #line 9 \"daily/algorithm/AdjacentAndMergeMinimumOr.hpp\"\n#include <utility>\n\
    #line 11 \"daily/algorithm/AdjacentAndMergeMinimumOr.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AndMergeOrPlan {\n  std::uint32_t value;\n  std::vector<int> ends;\n\
    };\n// ends gives exclusive ends of nonempty groups, each collapsed by AND.\n\
    inline AndMergeOrPlan adjacent_and_merge_minimum_or(const std::vector<std::uint32_t>\
    \ &a, int k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative merge\
    \ budget\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  int need = std::max(1, n - k);\n  const\
    \ auto groups = [&](std::uint32_t forbid, std::vector<int> *out) {\n    std::uint32_t\
    \ v = forbid;\n    int count = 0;\n    for (int i = 0; i < n; ++i) {\n      v\
    \ &= a[i];\n      if (!v) {\n        ++count;\n        v = forbid;\n        if\
    \ (out) {\n          out->push_back(i + 1);\n        }\n      }\n    }\n    if\
    \ (out && !out->empty()) {\n      out->back() = n; // append the uncut suffix\
    \ to a valid group\n    }\n    return count;\n  };\n  std::uint32_t mask = 0;\n\
    \  for (int i = 31; i >= 0; --i) {\n    auto cand = mask | (std::uint32_t{1} <<\
    \ i);\n    if (groups(cand, nullptr) >= need) {\n      mask = cand;\n    }\n \
    \ }\n  std::vector<int> ends;\n  groups(mask, &ends);\n  std::uint32_t value =\
    \ 0;\n  int l = 0;\n  for (auto r : ends) {\n    std::uint32_t v = ~std::uint32_t{0};\n\
    \    while (l < r) {\n      v &= a[l++];\n    }\n    value |= v;\n  }\n  return\
    \ {value, std::move(ends)};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AdjacentEqualShiftOrdering.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentEqualShiftOrdering.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentEqualShiftOrdering.hpp.html\n\
    #line 10 \"daily/algorithm/AdjacentEqualShiftOrdering.hpp\"\n\nnamespace eez::daily\
    \ {\n// net_shift[i] is added to positions i and i+1; negative is subtraction.\n\
    inline std::optional<std::vector<std::int64_t>>\nadjacent_equal_shift_ordering(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (n <= 1) {\n    return std::vector<std::int64_t>{};\n\
    \  }\n  std::int64_t alt = 0;\n  for (int i = 0; i < n; ++i) {\n    alt += (i\
    \ % 2 ? -std::int64_t(a[i]) : std::int64_t(a[i]));\n  }\n  if (n % 2 == 0 && alt\
    \ > 0) {\n    return std::nullopt;\n  }\n  // Odd length: constant target alt.\
    \ Even length: 0,...,0,-alt.\n  const std::int64_t base = n % 2 ? alt : 0;\n \
    \ std::vector<std::int64_t> shifts(n - 1);\n  std::int64_t prev = 0;\n  for (int\
    \ i = 0; i + 1 < n; ++i) {\n    shifts[i] = base - a[i] - prev;\n    prev = shifts[i];\n\
    \  }\n  return shifts;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LastPrefixSumsMonotoneFill.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPrefixSumsMonotoneFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastPrefixSumsMonotoneFill.hpp.html\n\
    #line 11 \"daily/algorithm/LastPrefixSumsMonotoneFill.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::int64_t>>\nlast_prefix_sums_monotone_fill(int\
    \ n, const std::vector<int> &s) {\n  if (n < 1 || s.empty() || s.size() > static_cast<std::size_t>(n))\
    \ {\n    throw std::invalid_argument(\"invalid prefix count\");\n  }\n  if (n\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too\
    \ many values\");\n  }\n  const int m = n - static_cast<int>(s.size()) + 1;\n\
    \  std::int64_t floor = std::int64_t(s.front()) / m, rem = std::int64_t(s.front())\
    \ % m;\n  if (rem < 0) {\n    --floor;\n    rem += m;\n  }\n  std::vector<std::int64_t>\
    \ x(n);\n  for (int i = 0; i < m; ++i) {\n    x[i] = floor + (i >= m - rem);\n\
    \  }\n  for (std::size_t i = 1; i < s.size(); ++i) {\n    x[m + static_cast<int>(i)\
    \ - 1] = std::int64_t(s[i]) - s[i - 1];\n  }\n  if (!std::is_sorted(x.begin(),\
    \ x.end())) {\n    return std::nullopt;\n  }\n  return x;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/PeriodicSubsequencePadding.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicSubsequencePadding.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicSubsequencePadding.hpp.html\n\
    #line 8 \"daily/algorithm/PeriodicSubsequencePadding.hpp\"\n#include <map>\n#line\
    \ 13 \"daily/algorithm/PeriodicSubsequencePadding.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PeriodicPadding {\n  std::vector<int> period;\n  std::vector<std::int64_t>\
    \ retained;\n  std::int64_t length;\n};\n// Compact output: prefix of infinite\
    \ period; retained[i] is the location of the old item i.\ninline std::optional<PeriodicPadding>\
    \ periodic_subsequence_padding(const std::vector<int> &a,\n                  \
    \                                                 int k) {\n  if (k < 1) {\n \
    \   throw std::invalid_argument(\"positive window required\");\n  }\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many values\");\n  }\n  if (a.empty()) {\n    return\
    \ PeriodicPadding{{}, {}, 0};\n  }\n  if (a.size() < static_cast<std::size_t>(k))\
    \ {\n    return PeriodicPadding{a,\n                           [&] {\n       \
    \                      std::vector<std::int64_t> v(a.size());\n              \
    \               for (std::size_t i = 0; i < v.size(); ++i) {\n               \
    \                v[i] = static_cast<std::int64_t>(i);\n                      \
    \       }\n                             return v;\n                          \
    \ }(),\n                           static_cast<std::int64_t>(a.size())};\n  }\n\
    \  std::map<int, int> pos;\n  std::vector<int> period;\n  for (int x : a) {\n\
    \    if (!pos.count(x)) {\n      if (static_cast<int>(period.size()) == k) {\n\
    \        return std::nullopt;\n      }\n      pos[x] = static_cast<int>(period.size());\n\
    \      period.push_back(x);\n    }\n  }\n  period.resize(k, a.front()); // fixed\
    \ canonical embedding; not necessarily shortest\n  std::vector<std::int64_t> where;\n\
    \  std::int64_t next = 0;\n  for (int x : a) {\n    auto at = next / k * k + pos[x];\n\
    \    if (at < next) {\n      at += k;\n    }\n    where.push_back(at);\n    next\
    \ = at + 1;\n  }\n  return PeriodicPadding{std::move(period), std::move(where),\
    \ next};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DeletedComponentSums.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeletedComponentSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeletedComponentSums.hpp.html\n\
    #line 8 \"daily/algorithm/DeletedComponentSums.hpp\"\n#include <set>\n#line 11\
    \ \"daily/algorithm/DeletedComponentSums.hpp\"\n\nnamespace eez::daily {\n// Remove\
    \ all positions once in order. Return max(0, sum of any full surviving component).\n\
    inline std::vector<std::int64_t> deleted_component_sums(const std::vector<int>\
    \ &a,\n                                                        const std::vector<int>\
    \ &order) {\n  if (a.size() != order.size()) {\n    throw std::invalid_argument(\"\
    invalid deletion count\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  std::vector<int> left(n), right(n), on(n);\n\
    \  std::vector<std::int64_t> sum(n), ans(n);\n  std::multiset<std::int64_t> cur;\n\
    \  for (int t = n - 1; t >= 0; --t) {\n    const int i = order[t];\n    if (i\
    \ < 0 || i >= n || on[i]) {\n      throw std::invalid_argument(\"order must be\
    \ a permutation\");\n    }\n    ans[t] = cur.empty() ? 0 : std::max<std::int64_t>(0,\
    \ *cur.rbegin());\n    int l = i, r = i;\n    std::int64_t s = a[i];\n    if (i\
    \ && on[i - 1]) {\n      l = left[i - 1];\n      s += sum[l];\n      cur.erase(cur.find(sum[l]));\n\
    \    }\n    if (i + 1 < n && on[i + 1]) {\n      r = right[i + 1];\n      s +=\
    \ sum[r];\n      cur.erase(cur.find(sum[r]));\n    }\n    on[i] = 1;\n    left[r]\
    \ = l;\n    right[l] = r;\n    sum[l] = s;\n    sum[r] = s;\n    cur.insert(s);\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoEndedCandidateRemovals.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedCandidateRemovals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedCandidateRemovals.hpp.html\n\
    #line 7 \"daily/algorithm/TwoEndedCandidateRemovals.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/TwoEndedCandidateRemovals.hpp\"\n#include <queue>\n\
    #line 13 \"daily/algorithm/TwoEndedCandidateRemovals.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CandidateRemovalTrace {\n  std::int64_t total;\n  std::vector<int>\
    \ order;\n};\n// Each round: choose minimum (cost, original index) among first/last\
    \ c survivors.\ninline CandidateRemovalTrace two_ended_candidate_removals(const\
    \ std::vector<int> &a, int k, int c) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (k < 0 || k > n || c <= 0) {\n    throw\
    \ std::invalid_argument(\"invalid candidates or steps\");\n  }\n  using Key =\
    \ std::pair<int, int>;\n  using Heap = std::priority_queue<Key, std::vector<Key>,\
    \ std::greater<Key>>;\n  Heap left, right;\n  int l = 0, r = n;\n  for (int j\
    \ = 0; j < c && l < r; ++j) {\n    left.emplace(a[l], l);\n    ++l;\n  }\n  for\
    \ (int j = 0; j < c && l < r; ++j) {\n    --r;\n    right.emplace(a[r], r);\n\
    \  }\n  CandidateRemovalTrace ans{0, {}};\n  ans.order.reserve(k);\n  for (int\
    \ j = 0; j < k; ++j) {\n    const bool take_left = right.empty() || (!left.empty()\
    \ && left.top() < right.top());\n    auto &heap = take_left ? left : right;\n\
    \    const auto [v, i] = heap.top();\n    heap.pop();\n    ans.total += v;\n \
    \   ans.order.push_back(i);\n    if (l < r) {\n      if (take_left) {\n      \
    \  left.emplace(a[l], l);\n        ++l;\n      } else {\n        --r;\n      \
    \  right.emplace(a[r], r);\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/LeftwardTransferPeak.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftwardTransferPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftwardTransferPeak.hpp.html\n\
    #line 11 \"daily/algorithm/LeftwardTransferPeak.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LeftwardTransferPeak {\n  int peak;\n  std::vector<std::int64_t> crossings;\n\
    };\n// crossings[i] units travel from i+1 to i; execute edges from right to left.\n\
    inline LeftwardTransferPeak leftward_transfer_peak(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  int h = 0;\n  std::int64_t pref = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    nonnegative stock required\");\n    }\n    pref += a[i];\n    h = std::max(h,\
    \ static_cast<int>((pref + i) / (i + 1)));\n  }\n  std::vector<std::int64_t> moved(n\
    \ ? n - 1 : 0);\n  std::int64_t incoming = 0;\n  for (int i = n - 1; i > 0; --i)\
    \ {\n    incoming = std::max<std::int64_t>(0, a[i] + incoming - h);\n    moved[i\
    \ - 1] = incoming;\n  }\n  return {h, std::move(moved)};\n}\n} // namespace eez::daily\n\
    #line 10 \"tests/sequence_transforms/range2_02.cpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <iostream>\n#include <random>\n#line 15 \"tests/sequence_transforms/range2_02.cpp\"\
    \nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using LV = std::vector<L>;\nusing U = std::uint32_t;\nstatic std::vector<V> words(int\
    \ n, int k, int off = 0) {\n  std::vector<V> w(1);\n  while (n--) {\n    std::vector<V>\
    \ f;\n    for (auto x : w) {\n      x.push_back(0);\n      for (int j = 0; j <\
    \ k; ++j) {\n        x.back() = j + off;\n        f.push_back(x);\n      }\n \
    \   }\n    w.swap(f);\n  }\n  return w;\n}\nstatic U partition(const std::vector<U>\
    \ &a, int k) {\n  int n = int(a.size());\n  U ans = ~U{0};\n  for (int m = 0;\
    \ m < (1 << (n - 1)); ++m) {\n    int count = 1 + std::popcount(unsigned(m));\n\
    \    if (n - count > k) {\n      continue;\n    }\n    U acc = 0, g = ~U{0};\n\
    \    for (int i = 0; i < n; ++i) {\n      g &= a[i];\n      if (i + 1 == n ||\
    \ (m >> i & 1)) {\n        acc |= g;\n        g = ~U{0};\n      }\n    }\n   \
    \ ans = std::min(ans, acc);\n  }\n  return ans;\n}\nstatic V stair(const V &freq)\
    \ {\n  int n = int(freq.size());\n  V d(n);\n  for (int i = 0; i < n; ++i) {\n\
    \    for (int j = 0; j < n; ++j) {\n      d[(i + j) % n] += freq[i] * (j + 1);\n\
    \    }\n  }\n  return d;\n}\nstatic bool flat(V d, int k, int l, int r) {\n  for\
    \ (int i = l; i + k <= r; ++i) {\n    int v = d[i];\n    for (int j = i; j < i\
    \ + k; ++j) {\n      d[j] -= v;\n    }\n  }\n  return std::all_of(d.begin() +\
    \ l, d.begin() + r, [](int x) { return x == 0; });\n}\nstatic L component(const\
    \ V &a, const V &cut) {\n  L v = 0, s = 0;\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    if (cut[i]) {\n      v = std::max(v, s);\n      s = 0;\n    } else\
    \ {\n      s += a[i];\n    }\n  }\n  return std::max(v, s);\n}\nstatic V hire(const\
    \ V &a, int k, int c) {\n  V avail(a.size()), ord;\n  std::iota(avail.begin(),\
    \ avail.end(), 0);\n  while (k--) {\n    int best = -1;\n    for (int j = 0; j\
    \ < int(avail.size()); ++j) {\n      if (j < c || j >= int(avail.size()) - c)\
    \ {\n        int i = avail[j];\n        if (best < 0 || std::pair(a[i], i) < std::pair(a[avail[best]],\
    \ avail[best])) {\n          best = j;\n        }\n      }\n    }\n    ord.push_back(avail[best]);\n\
    \    avail.erase(avail.begin() + best);\n  }\n  return ord;\n}\nstatic int transfer(const\
    \ V &a) {\n  std::set<V> seen{a};\n  std::vector<V> work{a};\n  int peak = INT_MAX;\n\
    \  while (!work.empty()) {\n    V u = work.back();\n    work.pop_back();\n   \
    \ peak = std::min(peak, *std::max_element(u.begin(), u.end()));\n    for (int\
    \ i = 1; i < int(u.size()); ++i) {\n      if (u[i]) {\n        V v = u;\n    \
    \    --v[i];\n        ++v[i - 1];\n        if (seen.insert(v).second) {\n    \
    \      work.push_back(v);\n        }\n      }\n    }\n  }\n  return peak;\n}\n\
    static bool lower_nondecreasing_target(const V &a) {\n  // Enumerate nondecreasing\
    \ final arrays and eliminate edge shifts directly.\n  int n = int(a.size());\n\
    \  if (n % 2 == 1) {\n    return true;\n  }\n  for (int m = 0; m <= n * 2;\n \
    \      ++m) { // targets -m,0,...,0 suffice to enumerate attainable alternating\
    \ sums\n    V q(n);\n    q[0] = -m;\n    L carry = 0;\n    for (int i = 0; i +\
    \ 1 < n; ++i) {\n      carry = q[i] - a[i] - carry;\n    }\n    if (L(a.back())\
    \ + carry == q.back()) {\n      return true;\n    }\n  }\n  return false;\n}\n\
    int main() {\n  long long count = 0;\n  std::mt19937 rng(2271600);\n  for (int\
    \ n = 1; n <= 5; ++n) {\n    auto w = words(n, 3);\n    auto possible = std::set<V>();\n\
    \    for (auto &f : w) {\n      auto q = stair(f);\n      possible.insert(q);\n\
    \      auto x = circular_staircase_additions(V(n), q);\n      assert(x && *x ==\
    \ LV(f.begin(), f.end()));\n      ++count;\n    }\n    for (int it = 0; it < 300;\
    \ ++it) {\n      V q(n);\n      for (auto &x : q) {\n        x = rng() % 4;\n\
    \      }\n      auto out = circular_staircase_additions(V(n), q);\n      // Inputs\
    \ are small: either output verifies immediately or enumerate all counts (max per-start\n\
    \      // <= 3/n).\n      bool yes = false;\n      for (auto &f : words(n, 4 /\
    \ n + 1)) {\n        if (stair(f) == q) {\n          yes = true;\n          break;\n\
    \        }\n      }\n      assert(bool(out) == yes);\n      ++count;\n    }\n\
    \    for (auto a : w) {\n      std::vector<U> ua(a.begin(), a.end());\n      for\
    \ (int k = 0; k < n; ++k) {\n        auto o = adjacent_and_merge_minimum_or(ua,\
    \ k);\n        assert(o.value == partition(ua, k) && n - int(o.ends.size()) <=\
    \ k);\n        U total = 0;\n        int lo = 0;\n        for (int hi : o.ends)\
    \ {\n          assert(hi > lo && hi <= n);\n          U cur = ~U{0};\n       \
    \   while (lo < hi) {\n            cur &= ua[lo++];\n          }\n          total\
    \ |= cur;\n        }\n        assert(lo == n && total == o.value);\n        ++count;\n\
    \      }\n      V signed_a = a;\n      for (int &x : signed_a) {\n        --x;\n\
    \      }\n      auto shifted = adjacent_equal_shift_ordering(signed_a);\n    \
    \  assert(bool(shifted) == lower_nondecreasing_target(signed_a));\n      if (shifted)\
    \ {\n        LV result(signed_a.begin(), signed_a.end());\n        for (int i\
    \ = 0; i + 1 < n; ++i) {\n          result[i] += (*shifted)[i];\n          result[i\
    \ + 1] += (*shifted)[i];\n        }\n        assert(std::is_sorted(result.begin(),\
    \ result.end()));\n      }\n      ++count;\n      for (int k = 1; k <= n + 1;\
    \ ++k) {\n        auto pad = periodic_subsequence_padding(a, k);\n        bool\
    \ ok = false;\n        if (k >= n) {\n          ok = true;\n        } else {\n\
    \          for (auto &pattern : words(k, 3)) {\n            int i = 0;\n     \
    \       for (int t = 0; t < n * k && i < n; ++t) {\n              if (pattern[t\
    \ % k] == a[i]) {\n                ++i;\n              }\n            }\n    \
    \        if (i == n) {\n              ok = true;\n              break;\n     \
    \       }\n          }\n        }\n        assert(bool(pad) == ok);\n        if\
    \ (pad) {\n          assert(pad->length <= L(n) * k);\n          for (int i =\
    \ 0; i < n; ++i) {\n            auto pos = pad->retained[i];\n            assert(pos\
    \ >= 0 && pos < pad->length && (i == 0 || pad->retained[i - 1] < pos) &&\n   \
    \                pad->period[pos % pad->period.size()] == a[i]);\n          }\n\
    \        }\n        ++count;\n      }\n      if (n <= 4) {\n        auto q = leftward_transfer_peak(a);\n\
    \        assert(q.peak == transfer(a));\n        LV replay(a.begin(), a.end());\n\
    \        for (int i = n - 1; i > 0; --i) {\n          assert(replay[i] >= q.crossings[i\
    \ - 1]);\n          replay[i] -= q.crossings[i - 1];\n          replay[i - 1]\
    \ += q.crossings[i - 1];\n        }\n        assert(*std::max_element(replay.begin(),\
    \ replay.end()) == q.peak);\n        ++count;\n      }\n    }\n    for (int z\
    \ = 0; z < 200; ++z) {\n      V a(n), p(n), order(n);\n      for (int &x : a)\
    \ {\n        x = int(rng() % 15) - 7;\n      }\n      for (int &x : p) {\n   \
    \     x = int(rng() % 9) - 4;\n      }\n      std::iota(order.begin(), order.end(),\
    \ 0);\n      std::shuffle(order.begin(), order.end(), rng);\n      auto del =\
    \ deleted_component_sums(a, order);\n      V cut(n);\n      for (int j = 0; j\
    \ < n; ++j) {\n        cut[order[j]] = 1;\n        assert(del[j] == component(a,\
    \ cut));\n        ++count;\n      }\n      int steps = rng() % (n + 1), c = 1\
    \ + rng() % (n + 2);\n      auto rem = two_ended_candidate_removals(a, steps,\
    \ c);\n      auto brute = hire(a, steps, c);\n      L sum = 0;\n      for (int\
    \ i : brute) {\n        sum += a[i];\n      }\n      assert(rem.order == brute\
    \ && rem.total == sum);\n      ++count;\n      int k = 1 + rng() % (n + 2);\n\
    \      FixedWindowAddSubrangeIndex ix(p, a, k);\n      V diff(n);\n      for (int\
    \ i = 0; i < n; ++i) {\n        diff[i] = a[i] - p[i];\n      }\n      for (int\
    \ l = 0; l <= n; ++l) {\n        for (int r = l; r <= n; ++r) {\n          assert(ix.reachable(l,\
    \ r) == flat(diff, k, l, r));\n          ++count;\n        }\n      }\n    }\n\
    \    // Exhaust all observed prefixes with total values from [-2,2] and compare\
    \ to sorted\n    // completions.\n    for (int k = 1; k <= n; ++k) {\n      std::set<V>\
    \ sums;\n      V prefix(n);\n      auto enumerate = [&](auto &&self, int i, int\
    \ lo, int s) -> void {\n        if (i == n) {\n          sums.emplace(prefix.end()\
    \ - k, prefix.end());\n          return;\n        }\n        for (int x = lo;\
    \ x <= 4; ++x) {\n          prefix[i] = s + x;\n          self(self, i + 1, x,\
    \ s + x);\n        }\n      };\n      enumerate(enumerate, 0, -4, 0);\n      for\
    \ (auto s : words(k, 5, -2)) {\n        auto got = last_prefix_sums_monotone_fill(n,\
    \ s);\n        assert(bool(got) == sums.count(s));\n        if (got) {\n     \
    \     assert(std::is_sorted(got->begin(), got->end()));\n          LV ps = *got;\n\
    \          std::partial_sum(ps.begin(), ps.end(), ps.begin());\n          assert(std::equal(s.begin(),\
    \ s.end(), ps.end() - k));\n        }\n        ++count;\n      }\n    }\n  }\n\
    \n  std::cout << count << \" range edit 02 oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/CircularStaircaseAdditions.hpp\"\n#include \"\
    daily/algorithm/FixedWindowAddSubrangeIndex.hpp\"\n#include \"daily/algorithm/AdjacentAndMergeMinimumOr.hpp\"\
    \n#include \"daily/algorithm/AdjacentEqualShiftOrdering.hpp\"\n#include \"daily/algorithm/LastPrefixSumsMonotoneFill.hpp\"\
    \n#include \"daily/algorithm/PeriodicSubsequencePadding.hpp\"\n#include \"daily/algorithm/DeletedComponentSums.hpp\"\
    \n#include \"daily/algorithm/TwoEndedCandidateRemovals.hpp\"\n#include \"daily/algorithm/LeftwardTransferPeak.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ L = std::int64_t;\nusing LV = std::vector<L>;\nusing U = std::uint32_t;\nstatic\
    \ std::vector<V> words(int n, int k, int off = 0) {\n  std::vector<V> w(1);\n\
    \  while (n--) {\n    std::vector<V> f;\n    for (auto x : w) {\n      x.push_back(0);\n\
    \      for (int j = 0; j < k; ++j) {\n        x.back() = j + off;\n        f.push_back(x);\n\
    \      }\n    }\n    w.swap(f);\n  }\n  return w;\n}\nstatic U partition(const\
    \ std::vector<U> &a, int k) {\n  int n = int(a.size());\n  U ans = ~U{0};\n  for\
    \ (int m = 0; m < (1 << (n - 1)); ++m) {\n    int count = 1 + std::popcount(unsigned(m));\n\
    \    if (n - count > k) {\n      continue;\n    }\n    U acc = 0, g = ~U{0};\n\
    \    for (int i = 0; i < n; ++i) {\n      g &= a[i];\n      if (i + 1 == n ||\
    \ (m >> i & 1)) {\n        acc |= g;\n        g = ~U{0};\n      }\n    }\n   \
    \ ans = std::min(ans, acc);\n  }\n  return ans;\n}\nstatic V stair(const V &freq)\
    \ {\n  int n = int(freq.size());\n  V d(n);\n  for (int i = 0; i < n; ++i) {\n\
    \    for (int j = 0; j < n; ++j) {\n      d[(i + j) % n] += freq[i] * (j + 1);\n\
    \    }\n  }\n  return d;\n}\nstatic bool flat(V d, int k, int l, int r) {\n  for\
    \ (int i = l; i + k <= r; ++i) {\n    int v = d[i];\n    for (int j = i; j < i\
    \ + k; ++j) {\n      d[j] -= v;\n    }\n  }\n  return std::all_of(d.begin() +\
    \ l, d.begin() + r, [](int x) { return x == 0; });\n}\nstatic L component(const\
    \ V &a, const V &cut) {\n  L v = 0, s = 0;\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    if (cut[i]) {\n      v = std::max(v, s);\n      s = 0;\n    } else\
    \ {\n      s += a[i];\n    }\n  }\n  return std::max(v, s);\n}\nstatic V hire(const\
    \ V &a, int k, int c) {\n  V avail(a.size()), ord;\n  std::iota(avail.begin(),\
    \ avail.end(), 0);\n  while (k--) {\n    int best = -1;\n    for (int j = 0; j\
    \ < int(avail.size()); ++j) {\n      if (j < c || j >= int(avail.size()) - c)\
    \ {\n        int i = avail[j];\n        if (best < 0 || std::pair(a[i], i) < std::pair(a[avail[best]],\
    \ avail[best])) {\n          best = j;\n        }\n      }\n    }\n    ord.push_back(avail[best]);\n\
    \    avail.erase(avail.begin() + best);\n  }\n  return ord;\n}\nstatic int transfer(const\
    \ V &a) {\n  std::set<V> seen{a};\n  std::vector<V> work{a};\n  int peak = INT_MAX;\n\
    \  while (!work.empty()) {\n    V u = work.back();\n    work.pop_back();\n   \
    \ peak = std::min(peak, *std::max_element(u.begin(), u.end()));\n    for (int\
    \ i = 1; i < int(u.size()); ++i) {\n      if (u[i]) {\n        V v = u;\n    \
    \    --v[i];\n        ++v[i - 1];\n        if (seen.insert(v).second) {\n    \
    \      work.push_back(v);\n        }\n      }\n    }\n  }\n  return peak;\n}\n\
    static bool lower_nondecreasing_target(const V &a) {\n  // Enumerate nondecreasing\
    \ final arrays and eliminate edge shifts directly.\n  int n = int(a.size());\n\
    \  if (n % 2 == 1) {\n    return true;\n  }\n  for (int m = 0; m <= n * 2;\n \
    \      ++m) { // targets -m,0,...,0 suffice to enumerate attainable alternating\
    \ sums\n    V q(n);\n    q[0] = -m;\n    L carry = 0;\n    for (int i = 0; i +\
    \ 1 < n; ++i) {\n      carry = q[i] - a[i] - carry;\n    }\n    if (L(a.back())\
    \ + carry == q.back()) {\n      return true;\n    }\n  }\n  return false;\n}\n\
    int main() {\n  long long count = 0;\n  std::mt19937 rng(2271600);\n  for (int\
    \ n = 1; n <= 5; ++n) {\n    auto w = words(n, 3);\n    auto possible = std::set<V>();\n\
    \    for (auto &f : w) {\n      auto q = stair(f);\n      possible.insert(q);\n\
    \      auto x = circular_staircase_additions(V(n), q);\n      assert(x && *x ==\
    \ LV(f.begin(), f.end()));\n      ++count;\n    }\n    for (int it = 0; it < 300;\
    \ ++it) {\n      V q(n);\n      for (auto &x : q) {\n        x = rng() % 4;\n\
    \      }\n      auto out = circular_staircase_additions(V(n), q);\n      // Inputs\
    \ are small: either output verifies immediately or enumerate all counts (max per-start\n\
    \      // <= 3/n).\n      bool yes = false;\n      for (auto &f : words(n, 4 /\
    \ n + 1)) {\n        if (stair(f) == q) {\n          yes = true;\n          break;\n\
    \        }\n      }\n      assert(bool(out) == yes);\n      ++count;\n    }\n\
    \    for (auto a : w) {\n      std::vector<U> ua(a.begin(), a.end());\n      for\
    \ (int k = 0; k < n; ++k) {\n        auto o = adjacent_and_merge_minimum_or(ua,\
    \ k);\n        assert(o.value == partition(ua, k) && n - int(o.ends.size()) <=\
    \ k);\n        U total = 0;\n        int lo = 0;\n        for (int hi : o.ends)\
    \ {\n          assert(hi > lo && hi <= n);\n          U cur = ~U{0};\n       \
    \   while (lo < hi) {\n            cur &= ua[lo++];\n          }\n          total\
    \ |= cur;\n        }\n        assert(lo == n && total == o.value);\n        ++count;\n\
    \      }\n      V signed_a = a;\n      for (int &x : signed_a) {\n        --x;\n\
    \      }\n      auto shifted = adjacent_equal_shift_ordering(signed_a);\n    \
    \  assert(bool(shifted) == lower_nondecreasing_target(signed_a));\n      if (shifted)\
    \ {\n        LV result(signed_a.begin(), signed_a.end());\n        for (int i\
    \ = 0; i + 1 < n; ++i) {\n          result[i] += (*shifted)[i];\n          result[i\
    \ + 1] += (*shifted)[i];\n        }\n        assert(std::is_sorted(result.begin(),\
    \ result.end()));\n      }\n      ++count;\n      for (int k = 1; k <= n + 1;\
    \ ++k) {\n        auto pad = periodic_subsequence_padding(a, k);\n        bool\
    \ ok = false;\n        if (k >= n) {\n          ok = true;\n        } else {\n\
    \          for (auto &pattern : words(k, 3)) {\n            int i = 0;\n     \
    \       for (int t = 0; t < n * k && i < n; ++t) {\n              if (pattern[t\
    \ % k] == a[i]) {\n                ++i;\n              }\n            }\n    \
    \        if (i == n) {\n              ok = true;\n              break;\n     \
    \       }\n          }\n        }\n        assert(bool(pad) == ok);\n        if\
    \ (pad) {\n          assert(pad->length <= L(n) * k);\n          for (int i =\
    \ 0; i < n; ++i) {\n            auto pos = pad->retained[i];\n            assert(pos\
    \ >= 0 && pos < pad->length && (i == 0 || pad->retained[i - 1] < pos) &&\n   \
    \                pad->period[pos % pad->period.size()] == a[i]);\n          }\n\
    \        }\n        ++count;\n      }\n      if (n <= 4) {\n        auto q = leftward_transfer_peak(a);\n\
    \        assert(q.peak == transfer(a));\n        LV replay(a.begin(), a.end());\n\
    \        for (int i = n - 1; i > 0; --i) {\n          assert(replay[i] >= q.crossings[i\
    \ - 1]);\n          replay[i] -= q.crossings[i - 1];\n          replay[i - 1]\
    \ += q.crossings[i - 1];\n        }\n        assert(*std::max_element(replay.begin(),\
    \ replay.end()) == q.peak);\n        ++count;\n      }\n    }\n    for (int z\
    \ = 0; z < 200; ++z) {\n      V a(n), p(n), order(n);\n      for (int &x : a)\
    \ {\n        x = int(rng() % 15) - 7;\n      }\n      for (int &x : p) {\n   \
    \     x = int(rng() % 9) - 4;\n      }\n      std::iota(order.begin(), order.end(),\
    \ 0);\n      std::shuffle(order.begin(), order.end(), rng);\n      auto del =\
    \ deleted_component_sums(a, order);\n      V cut(n);\n      for (int j = 0; j\
    \ < n; ++j) {\n        cut[order[j]] = 1;\n        assert(del[j] == component(a,\
    \ cut));\n        ++count;\n      }\n      int steps = rng() % (n + 1), c = 1\
    \ + rng() % (n + 2);\n      auto rem = two_ended_candidate_removals(a, steps,\
    \ c);\n      auto brute = hire(a, steps, c);\n      L sum = 0;\n      for (int\
    \ i : brute) {\n        sum += a[i];\n      }\n      assert(rem.order == brute\
    \ && rem.total == sum);\n      ++count;\n      int k = 1 + rng() % (n + 2);\n\
    \      FixedWindowAddSubrangeIndex ix(p, a, k);\n      V diff(n);\n      for (int\
    \ i = 0; i < n; ++i) {\n        diff[i] = a[i] - p[i];\n      }\n      for (int\
    \ l = 0; l <= n; ++l) {\n        for (int r = l; r <= n; ++r) {\n          assert(ix.reachable(l,\
    \ r) == flat(diff, k, l, r));\n          ++count;\n        }\n      }\n    }\n\
    \    // Exhaust all observed prefixes with total values from [-2,2] and compare\
    \ to sorted\n    // completions.\n    for (int k = 1; k <= n; ++k) {\n      std::set<V>\
    \ sums;\n      V prefix(n);\n      auto enumerate = [&](auto &&self, int i, int\
    \ lo, int s) -> void {\n        if (i == n) {\n          sums.emplace(prefix.end()\
    \ - k, prefix.end());\n          return;\n        }\n        for (int x = lo;\
    \ x <= 4; ++x) {\n          prefix[i] = s + x;\n          self(self, i + 1, x,\
    \ s + x);\n        }\n      };\n      enumerate(enumerate, 0, -4, 0);\n      for\
    \ (auto s : words(k, 5, -2)) {\n        auto got = last_prefix_sums_monotone_fill(n,\
    \ s);\n        assert(bool(got) == sums.count(s));\n        if (got) {\n     \
    \     assert(std::is_sorted(got->begin(), got->end()));\n          LV ps = *got;\n\
    \          std::partial_sum(ps.begin(), ps.end(), ps.begin());\n          assert(std::equal(s.begin(),\
    \ s.end(), ps.end() - k));\n        }\n        ++count;\n      }\n    }\n  }\n\
    \n  std::cout << count << \" range edit 02 oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CircularStaircaseAdditions.hpp
  - daily/algorithm/FixedWindowAddSubrangeIndex.hpp
  - daily/algorithm/AdjacentAndMergeMinimumOr.hpp
  - daily/algorithm/AdjacentEqualShiftOrdering.hpp
  - daily/algorithm/LastPrefixSumsMonotoneFill.hpp
  - daily/algorithm/PeriodicSubsequencePadding.hpp
  - daily/algorithm/DeletedComponentSums.hpp
  - daily/algorithm/TwoEndedCandidateRemovals.hpp
  - daily/algorithm/LeftwardTransferPeak.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_02.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_02.cpp
- /library/tests/sequence_transforms/range2_02.cpp.html
title: tests/sequence_transforms/range2_02.cpp
---
