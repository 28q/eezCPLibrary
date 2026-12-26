---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingOrXorLeaves.hpp
    title: "\u5404\u6BB5\u3067 OR \u3068 XOR \u304C\u4EA4\u66FF\u3059\u308B\u5217\u6298\
      \u308A\u7573\u307F\u3092\u4E00\u70B9\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CircularTripleSliceDraft.hpp
    title: "\u4E21\u96A3\u3082\u6D88\u3048\u308B\u5186\u5F62\u306E\u53D6\u308A\u5206\
      \u3051\u3067\u81EA\u5206\u306E\u5408\u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactStackTopChanges.hpp
    title: "\u53D6\u308A\u51FA\u3057\u3068\u623B\u3057\u3092\u3061\u3087\u3046\u3069\
      \ K \u56DE\u884C\u3063\u305F\u5F8C\u306E\u6700\u5927\u306E\u5148\u982D\u5024\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GreaterCountStreamSplit.hpp
    title: "\u5148\u884C\u3059\u308B\u5927\u304D\u306A\u5024\u306E\u500B\u6570\u3067\
      \u4E8C\u5217\u306B\u632F\u308A\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingSubrangeEditIndex.hpp
    title: "\u4EFB\u610F\u306E\u90E8\u5206\u533A\u9593\u3092\u975E\u6E1B\u5C11\u306B\
      \u3059\u308B\u6700\u5C0F\u5358\u4F4D\u52A0\u7B97\u6570\u3092\u7B54\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedPilePrefixAllocation.hpp
    title: "\u8907\u6570\u306E\u5C71\u304B\u3089\u5148\u982D\u5074\u3060\u3051\u3092\
      \u5408\u8A08\u3061\u3087\u3046\u3069 K \u500B\u53D6\u3063\u3066\u5F97\u70B9\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SameParityClassRepairs.hpp
    title: "\u5076\u5947\u4F4D\u7F6E\u3092\u5225\u3005\u306E\u5B9A\u6570\u3078\u6700\
      \u5C11\u7F6E\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrictShelfHarvest.hpp
    title: "\u9023\u7D9A\u3059\u308B\u68DA\u304B\u3089\u53F3\u307B\u3069\u591A\u304F\
      \u53D6\u308A\u51FA\u3057\u3066\u8AAD\u3081\u308B\u518A\u6570\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TimedMultipliersEndPicks.hpp
    title: "\u6642\u523B\u5225\u306E\u500D\u7387\u3067\u5DE6\u53F3\u7AEF\u304B\u3089\
      \u9078\u3076\u6700\u5927\u5F97\u70B9\u3092\u6C42\u3081\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StrictShelfHarvest.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictShelfHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictShelfHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct StrictShelfPlan\
    \ {\n  std::int64_t total;\n  int first;\n  std::vector<int> taken;\n};\ninline\
    \ StrictShelfPlan strict_shelf_harvest(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<int> st;\n  std::vector<std::int64_t> d(n);\n  int end = -1;\n\
    \  std::int64_t best = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0)\
    \ {\n      throw std::invalid_argument(\"negative shelf\");\n    }\n    auto g\
    \ = std::int64_t(a[i]) - i;\n    while (!st.empty() && std::int64_t(a[st.back()])\
    \ - st.back() >= g) {\n      st.pop_back();\n    }\n    int j = st.empty() ? -1\
    \ : st.back(), len = std::min(a[i], i - j);\n    d[i] = (j >= 0 ? d[j] : 0) +\
    \ std::int64_t(len) * (2LL * a[i] - len + 1) / 2;\n    if (d[i] > best) {\n  \
    \    best = d[i];\n      end = i;\n    }\n    st.push_back(i);\n  }\n  std::vector<int>\
    \ out;\n  std::int64_t lim = std::numeric_limits<std::int64_t>::max();\n  for\
    \ (int i = end; i >= 0; --i) {\n    lim = std::min<std::int64_t>(a[i], lim - 1);\n\
    \    if (lim <= 0) {\n      break;\n    }\n    out.push_back(static_cast<int>(lim));\n\
    \  }\n  int l = end + 1 - static_cast<int>(out.size());\n  std::reverse(out.begin(),\
    \ out.end());\n  return {best, l, out};\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/GreaterCountStreamSplit.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreaterCountStreamSplit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GreaterCountStreamSplit.hpp.html\n\
    #line 5 \"daily/algorithm/GreaterCountStreamSplit.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/GreaterCountStreamSplit.hpp\"\n\nnamespace eez::daily {\n\
    inline std::array<std::vector<int>, 2> greater_count_stream_split(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto coord\
    \ = a;\n  std::sort(coord.begin(), coord.end());\n  coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n  std::vector<int> tree(coord.size() + 1);\n  std::array<std::vector<int>,\
    \ 2> out;\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    int j\
    \ = 1 +\n            static_cast<int>(std::lower_bound(coord.begin(), coord.end(),\
    \ a[i]) - coord.begin()),\n        sm = 0;\n    for (int t = j; t; t -= t & -t)\
    \ {\n      sm += tree[t];\n    }\n    int bal = static_cast<int>(out[0].size())\
    \ - static_cast<int>(out[1].size()), delta = bal - sm;\n    int side = i < 2 ?\
    \ i : ((delta < 0 || (delta == 0 && bal > 0)) ? 1 : 0);\n    out[side].push_back(i);\n\
    \    for (int t = j; t < static_cast<int>(tree.size()); t += t & -t) {\n     \
    \ tree[t] += side ? -1 : 1;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/SameParityClassRepairs.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameParityClassRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameParityClassRepairs.hpp.html\n\
    #line 8 \"daily/algorithm/SameParityClassRepairs.hpp\"\n#include <functional>\n\
    #line 10 \"daily/algorithm/SameParityClassRepairs.hpp\"\n#include <map>\n#line\
    \ 12 \"daily/algorithm/SameParityClassRepairs.hpp\"\n#include <utility>\n#line\
    \ 14 \"daily/algorithm/SameParityClassRepairs.hpp\"\n\nnamespace eez::daily {\n\
    struct ParityClassPlan {\n  int changes, even, odd;\n};\ninline ParityClassPlan\
    \ same_parity_class_repairs(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  std::array<std::map<int, int>, 2> cnt;\n  for (int\
    \ i = 0; i < static_cast<int>(a.size()); ++i) {\n    ++cnt[i % 2][a[i]];\n  }\n\
    \  std::array<std::vector<E>, 2> top;\n  for (int s = 0; s < 2; ++s) {\n    auto\
    \ &v = top[s];\n    for (auto [x, k] : cnt[s]) {\n      v.emplace_back(k, x);\n\
    \    }\n    int fresh = 0;\n    while (v.size() < 2) {\n      while (cnt[s].contains(fresh))\
    \ {\n        ++fresh;\n      }\n      v.emplace_back(0, fresh++);\n    }\n   \
    \ std::sort(v.begin(), v.end(), std::greater<E>());\n    v.resize(2);\n  }\n \
    \ int n = static_cast<int>(a.size());\n  ParityClassPlan best{n + 1, 0, 1};\n\
    \  for (auto [u, x] : top[0]) {\n    for (auto [v, y] : top[1]) {\n      if (x\
    \ != y && n - u - v < best.changes) {\n        best = {n - u - v, x, y};\n   \
    \   }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CircularTripleSliceDraft.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularTripleSliceDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularTripleSliceDraft.hpp.html\n\
    #line 10 \"daily/algorithm/CircularTripleSliceDraft.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t circular_triple_slice_draft(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  if (n % 3) {\n    throw std::invalid_argument(\"\
    length not divisible by 3\");\n  }\n  if (!n) {\n    return 0;\n  }\n  int k =\
    \ n / 3;\n  auto line = [&](int l, int r) {\n    constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n\
    \    std::vector<std::int64_t> prev(k + 1, neg), old = prev, now = prev;\n   \
    \ prev[0] = old[0] = 0;\n    for (int i = l; i < r; ++i) {\n      now = prev;\n\
    \      for (int j = 1; j <= k; ++j) {\n        if (old[j - 1] != neg) {\n    \
    \      now[j] = std::max(now[j], old[j - 1] + a[i]);\n        }\n      }\n   \
    \   old.swap(prev);\n      prev.swap(now);\n    }\n    return prev[k];\n  };\n\
    \  return std::max(line(0, n - 1), line(1, n));\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TimedMultipliersEndPicks.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedMultipliersEndPicks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimedMultipliersEndPicks.hpp.html\n\
    #line 10 \"daily/algorithm/TimedMultipliersEndPicks.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::int64_t timed_multipliers_end_picks(const std::vector<int> &a,\n\
    \                                                const std::vector<int> &weights)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (weights.size()\
    \ > a.size()) {\n    throw std::invalid_argument(\"too many moves\");\n  }\n \
    \ int m = static_cast<int>(weights.size()), n = static_cast<int>(a.size());\n\
    \  std::vector<std::int64_t> d(m + 1);\n  auto add = [](std::int64_t x, std::int64_t\
    \ y) {\n    if ((y > 0 && x > std::numeric_limits<std::int64_t>::max() - y) ||\n\
    \        (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y)) {\n    \
    \  throw std::overflow_error(\"score out of range\");\n    }\n    return x + y;\n\
    \  };\n  for (int i = m - 1; i >= 0; --i) {\n    for (int l = 0; l <= i; ++l)\
    \ {\n      int r = n - 1 - i + l;\n      auto x = add(d[l + 1], std::int64_t(a[l])\
    \ * weights[i]),\n           y = add(d[l], std::int64_t(a[r]) * weights[i]);\n\
    \      d[l] = std::max(x, y);\n    }\n  }\n  return d[0];\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/IncreasingSubrangeEditIndex.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSubrangeEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSubrangeEditIndex.hpp.html\n\
    #line 5 \"daily/algorithm/IncreasingSubrangeEditIndex.hpp\"\n#include <bit>\n\
    #line 11 \"daily/algorithm/IncreasingSubrangeEditIndex.hpp\"\n\nnamespace eez::daily\
    \ {\nclass IncreasingSubrangeEditIndex {\n  std::vector<int> a_;\n  std::vector<std::int64_t>\
    \ pref_;\n  std::vector<std::vector<int>> go_;\n  std::vector<std::vector<std::int64_t>>\
    \ sums_;\n\npublic:\n  explicit IncreasingSubrangeEditIndex(const std::vector<int>\
    \ &a) : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = static_cast<int>(a.size()),\n        levels = std::max(1, static_cast<int>(std::bit_width(static_cast<unsigned>(n))));\n\
    \    pref_.assign(n + 1, 0);\n    go_.assign(levels, std::vector<int>(n + 1, n));\n\
    \    sums_.assign(levels, std::vector<std::int64_t>(n + 1));\n    std::vector<int>\
    \ st;\n    for (int i = 0; i < n; ++i) {\n      pref_[i + 1] = pref_[i] + a[i];\n\
    \    }\n    for (int i = n - 1; i >= 0; --i) {\n      while (!st.empty() && a[st.back()]\
    \ <= a[i]) {\n        st.pop_back();\n      }\n      int j = st.empty() ? n :\
    \ st.back();\n      go_[0][i] = j;\n      sums_[0][i] = std::int64_t(a[i]) * (j\
    \ - i);\n      st.push_back(i);\n    }\n    for (int j = 1; j < levels; ++j) {\n\
    \      for (int i = 0; i < n; ++i) {\n        int m = go_[j - 1][i];\n       \
    \ go_[j][i] = go_[j - 1][m];\n        sums_[j][i] = sums_[j - 1][i] + sums_[j\
    \ - 1][m];\n      }\n    }\n  }\n  std::int64_t cost(int l, int r) const {\n \
    \   if (l < 0 || l > r || static_cast<std::size_t>(r) > a_.size()) {\n      throw\
    \ std::out_of_range(\"bad interval\");\n    }\n    if (l == r) {\n      return\
    \ 0;\n    }\n    std::int64_t total = 0;\n    int p = l;\n    for (int j = static_cast<int>(go_.size())\
    \ - 1; j >= 0; --j) {\n      int q = go_[j][p];\n      if (q <= r) {\n       \
    \ total += sums_[j][p];\n        p = q;\n      }\n    }\n    if (p < r) {\n  \
    \    total += std::int64_t(a_[p]) * (r - p);\n    }\n    return total - (pref_[r]\
    \ - pref_[l]);\n  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AlternatingOrXorLeaves.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingOrXorLeaves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingOrXorLeaves.hpp.html\n\
    #line 11 \"daily/algorithm/AlternatingOrXorLeaves.hpp\"\n\nnamespace eez::daily\
    \ {\nclass AlternatingOrXorLeaves {\n  int n_;\n  std::vector<std::uint32_t> t_;\n\
    \npublic:\n  explicit AlternatingOrXorLeaves(const std::vector<std::uint32_t>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (!std::has_single_bit(a.size())) {\n      throw std::invalid_argument(\"length\
    \ must be a positive power of two\");\n    }\n    n_ = static_cast<int>(a.size());\n\
    \    t_.resize(2 * a.size());\n    std::copy(a.begin(), a.end(), t_.begin() +\
    \ n_);\n    bool is_or = true;\n    for (int width = n_ / 2; width; width /= 2)\
    \ {\n      for (int i = width; i < 2 * width; ++i) {\n        t_[i] = is_or ?\
    \ (t_[2 * i] | t_[2 * i + 1]) : (t_[2 * i] ^ t_[2 * i + 1]);\n      }\n      is_or\
    \ = !is_or;\n    }\n  }\n  std::uint32_t assign(int i, std::uint32_t x) {\n  \
    \  if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"invalid leaf\");\n\
    \    }\n    int j = n_ + i;\n    t_[j] = x;\n    bool is_or = true;\n    while\
    \ (j > 1) {\n      j /= 2;\n      t_[j] = is_or ? (t_[2 * j] | t_[2 * j + 1])\
    \ : (t_[2 * j] ^ t_[2 * j + 1]);\n      is_or = !is_or;\n    }\n    return value();\n\
    \  }\n  std::uint32_t value() const { return t_[1]; }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/OrderedPilePrefixAllocation.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPilePrefixAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPilePrefixAllocation.hpp.html\n\
    #line 8 \"daily/algorithm/OrderedPilePrefixAllocation.hpp\"\n#include <optional>\n\
    #line 11 \"daily/algorithm/OrderedPilePrefixAllocation.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t>\nordered_pile_prefix_allocation(const\
    \ std::vector<std::vector<int>> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative quota\");\n  }\n  if (k > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"quota too large\");\n  }\n  std::size_t\
    \ have = 0;\n  for (auto &row : a) {\n    have += std::min<std::size_t>(k - have,\
    \ row.size());\n  }\n  if (have < static_cast<std::size_t>(k)) {\n    return std::nullopt;\n\
    \  }\n  constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n  std::vector<std::int64_t>\
    \ d(k + 1, neg);\n  d[0] = 0;\n  for (auto &row : a) {\n    auto nx = d;\n   \
    \ std::int64_t prefix = 0;\n    int limit = static_cast<int>(std::min<std::size_t>(k,\
    \ row.size()));\n    for (int t = 1; t <= limit; ++t) {\n      prefix += row[t\
    \ - 1];\n      for (int j = 0; j + t <= k; ++j) {\n        if (d[j] != neg) {\n\
    \          nx[j + t] = std::max(nx[j + t], d[j] + prefix);\n        }\n      }\n\
    \    }\n    d.swap(nx);\n  }\n  return d[k];\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ExactStackTopChanges.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStackTopChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStackTopChanges.hpp.html\n\
    #line 11 \"daily/algorithm/ExactStackTopChanges.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> exact_stack_top_changes(const std::vector<int>\
    \ &a, std::uint64_t k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  if (k == 0) {\n    return a[0];\n  }\n \
    \ if (a.size() == 1) {\n    return k % 2 ? std::nullopt : std::optional<int>(a[0]);\n\
    \  }\n  std::size_t cnt = static_cast<std::size_t>(std::min<std::uint64_t>(a.size(),\
    \ k - 1));\n  std::optional<int> best;\n  if (cnt) {\n    best = *std::max_element(a.begin(),\
    \ a.begin() + cnt);\n  }\n  if (k < a.size() && (!best || *best < a[static_cast<std::size_t>(k)]))\
    \ {\n    best = a[static_cast<std::size_t>(k)];\n  }\n  return best;\n}\n} //\
    \ namespace eez::daily\n#line 10 \"tests/sequence_transforms/range2_06.cpp\"\n\
    #include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nstatic std::vector<V> words(int n, int base) {\n  std::vector<V>\
    \ w(1);\n  while (n--) {\n    std::vector<V> t;\n    for (auto a : w) {\n    \
    \  a.push_back(0);\n      for (int i = 0; i < base; ++i) {\n        a.back() =\
    \ i;\n        t.push_back(a);\n      }\n    }\n    w.swap(t);\n  }\n  return w;\n\
    }\nstatic int shelf(const V &a, int p, int need) {\n  if (p == (int)a.size())\
    \ {\n    return 0;\n  }\n  int best = 0;\n  for (int x = need; x <= a[p]; ++x)\
    \ {\n    best = std::max(best, x + shelf(a, p + 1, x + 1));\n  }\n  return best;\n\
    }\nstatic int draft(const V &a) {\n  if (a.empty()) {\n    return 0;\n  }\n  int\
    \ best = INT_MIN;\n  for (int j = 0; j < (int)a.size(); ++j) {\n    V b;\n   \
    \ for (int i = 0; i < (int)a.size(); ++i) {\n      if (i != j && i != (j + 1)\
    \ % (int)a.size() && i != (j + (int)a.size() - 1) % (int)a.size()) {\n       \
    \ b.push_back(a[i]);\n      }\n    }\n    best = std::max(best, a[j] + draft(b));\n\
    \  }\n  return best;\n}\nstatic int mult(const V &a, const V &w, int i, int l,\
    \ int r) {\n  return i == (int)w.size() ? 0\n                            : std::max(w[i]\
    \ * a[l] + mult(a, w, i + 1, l + 1, r),\n                                    \
    \   w[i] * a[r - 1] + mult(a, w, i + 1, l, r - 1));\n}\nstatic int quota(const\
    \ std::vector<V> &piles, int rem, int j) {\n  if (j == (int)piles.size()) {\n\
    \    return rem == 0 ? 0 : INT_MIN / 4;\n  }\n  int v = INT_MIN / 4, sum = 0;\n\
    \  for (int c = 0; c <= std::min(rem, (int)piles[j].size()); ++c) {\n    v = std::max(v,\
    \ sum + quota(piles, rem - c, j + 1));\n    if (c < (int)piles[j].size()) {\n\
    \      sum += piles[j][c];\n    }\n  }\n  return v;\n}\nstatic std::optional<int>\
    \ top(const V &a, int k) {\n  using S = std::pair<V, V>;\n  std::set<S> w{{a,\
    \ {}}};\n  for (int j = 0; j < k; ++j) {\n    std::set<S> nxt;\n    for (auto\
    \ [stack, bag] : w) {\n      if (!stack.empty()) {\n        auto p = stack, q\
    \ = bag;\n        q.push_back(p[0]);\n        std::sort(q.begin(), q.end());\n\
    \        p.erase(p.begin());\n        nxt.emplace(p, q);\n      }\n      for (int\
    \ i = 0; i < (int)bag.size(); ++i) {\n        auto p = stack, q = bag;\n     \
    \   p.insert(p.begin(), q[i]);\n        q.erase(q.begin() + i);\n        nxt.emplace(p,\
    \ q);\n      }\n    }\n    w.swap(nxt);\n  }\n  std::optional<int> best;\n  for\
    \ (auto &[p, q] : w) {\n    if (!p.empty() && (!best || *best < p[0])) {\n   \
    \   best = p[0];\n    }\n  }\n  return best;\n}\nint main() {\n  int tests = 0;\n\
    \  std::mt19937 rng(270006);\n  for (int n = 1; n <= 6; ++n) {\n    for (auto\
    \ a : words(n, 3)) {\n      auto s = strict_shelf_harvest(a);\n      int best\
    \ = 0;\n      for (int l = 0; l < n; ++l) {\n        best = std::max(best, shelf(a,\
    \ l, 1));\n      }\n      assert(s.total == best);\n      int sum = 0, last =\
    \ 0;\n      for (int i = 0; i < (int)s.taken.size(); ++i) {\n        assert(last\
    \ < s.taken[i] && s.taken[i] <= a[s.first + i]);\n        last = s.taken[i];\n\
    \        sum += last;\n      }\n      assert(sum == best);\n      ++tests;\n \
    \     auto split = greater_count_stream_split(a);\n      std::array<V, 2> p;\n\
    \      for (int i = 0; i < n; ++i) {\n        V counts(2);\n        for (int j\
    \ = 0; j < 2; ++j) {\n          for (int x : p[j]) {\n            counts[j] +=\
    \ a[x] > a[i];\n          }\n        }\n        int dest = i < 2 ? i\n       \
    \                  : (counts[0] > counts[1]        ? 0\n                     \
    \       : counts[0] < counts[1]      ? 1\n                            : p[0].size()\
    \ <= p[1].size() ? 0\n                                                       \
    \  : 1);\n        p[dest].push_back(i);\n      }\n      assert(split == p);\n\
    \      ++tests;\n      auto plan = same_parity_class_repairs(a);\n      best =\
    \ n + 1;\n      for (int x = 0; x < 5; ++x) {\n        for (int y = 0; y < 5;\
    \ ++y) {\n          if (x != y) {\n            int q = 0;\n            for (int\
    \ i = 0; i < n; ++i) {\n              q += a[i] != (i % 2 ? y : x);\n        \
    \    }\n            best = std::min(best, q);\n          }\n        }\n      }\n\
    \      int mism = 0;\n      for (int i = 0; i < n; ++i) {\n        mism += a[i]\
    \ != (i % 2 ? plan.odd : plan.even);\n      }\n      assert(plan.even != plan.odd\
    \ && plan.changes == mism && best == mism);\n      ++tests;\n      for (int &x\
    \ : a) {\n        --x;\n      }\n      if (n % 3 == 0) {\n        assert(circular_triple_slice_draft(a)\
    \ == draft(a));\n        ++tests;\n      }\n      IncreasingSubrangeEditIndex\
    \ index(a);\n      for (int l = 0; l <= n; ++l) {\n        for (int r = l; r <=\
    \ n; ++r) {\n          int sum = 0, mx = INT_MIN;\n          for (int i = l; i\
    \ < r; ++i) {\n            mx = std::max(mx, a[i]);\n            sum += mx - a[i];\n\
    \          }\n          assert(index.cost(l, r) == sum);\n          ++tests;\n\
    \        }\n      }\n      if (n <= 4) {\n        for (int k = 0; k <= 7; ++k)\
    \ {\n          assert(exact_stack_top_changes(a, k) == top(a, k));\n         \
    \ ++tests;\n        }\n      }\n      for (int q = 0; q < 5; ++q) {\n        int\
    \ m = rng() % (n + 1);\n        V w(m);\n        for (int &x : w) {\n        \
    \  x = (int)(rng() % 9) - 4;\n        }\n        assert(timed_multipliers_end_picks(a,\
    \ w) == mult(a, w, 0, 0, n));\n        ++tests;\n      }\n    }\n  }\n  for (int\
    \ lvl = 0; lvl <= 5; ++lvl) {\n    int n = 1 << lvl;\n    std::vector<std::uint32_t>\
    \ a(n);\n    for (auto &x : a) {\n      x = rng();\n    }\n    AlternatingOrXorLeaves\
    \ seg(a);\n    for (int q = 0; q < 80; ++q) {\n      int pos = rng() % n;\n  \
    \    auto x = rng();\n      a[pos] = x;\n      auto v = seg.assign(pos, x);\n\
    \      auto t = a;\n      bool odd = true;\n      while (t.size() > 1) {\n   \
    \     std::vector<std::uint32_t> b;\n        for (std::size_t i = 0; i < t.size();\
    \ i += 2) {\n          b.push_back(odd ? (t[i] | t[i + 1]) : (t[i] ^ t[i + 1]));\n\
    \        }\n        t.swap(b);\n        odd = !odd;\n      }\n      assert(v ==\
    \ t[0] && seg.value() == v);\n      ++tests;\n    }\n  }\n  for (int q = 0; q\
    \ < 2500; ++q) {\n    int n = rng() % 6;\n    std::vector<V> p(n);\n    int total\
    \ = 0;\n    for (auto &row : p) {\n      row.resize(rng() % 4);\n      total +=\
    \ (int)row.size();\n      for (auto &x : row) {\n        x = (int)(rng() % 13)\
    \ - 6;\n      }\n    }\n    int k = rng() % (total + 3);\n    auto s = ordered_pile_prefix_allocation(p,\
    \ k);\n    assert(bool(s) == (k <= total));\n    if (s) {\n      assert(*s ==\
    \ quota(p, k, 0));\n    }\n    ++tests;\n  }\n  assert(!exact_stack_top_changes({},\
    \ 0) && !exact_stack_top_changes({10}, UINT64_MAX));\n  assert(exact_stack_top_changes({-1,\
    \ -2}, UINT64_MAX) == -1);\n  bool threw = false;\n  try {\n    (void)timed_multipliers_end_picks(V(3,\
    \ INT_MIN), V(3, INT_MIN));\n  } catch (const std::overflow_error &) {\n    threw\
    \ = true;\n  }\n  assert(threw);\n  IncreasingSubrangeEditIndex bounds({INT_MAX,\
    \ INT_MIN});\n  assert(bounds.cost(0, 2) == 4294967295LL);\n  assert(strict_shelf_harvest({INT_MAX,\
    \ INT_MAX}).total == 2LL * INT_MAX - 1);\n  std::cout << tests << \" range edit\
    \ 06 oracle comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/StrictShelfHarvest.hpp\"\n#include \"daily/algorithm/GreaterCountStreamSplit.hpp\"\
    \n#include \"daily/algorithm/SameParityClassRepairs.hpp\"\n#include \"daily/algorithm/CircularTripleSliceDraft.hpp\"\
    \n#include \"daily/algorithm/TimedMultipliersEndPicks.hpp\"\n#include \"daily/algorithm/IncreasingSubrangeEditIndex.hpp\"\
    \n#include \"daily/algorithm/AlternatingOrXorLeaves.hpp\"\n#include \"daily/algorithm/OrderedPilePrefixAllocation.hpp\"\
    \n#include \"daily/algorithm/ExactStackTopChanges.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing\
    \ L = std::int64_t;\nstatic std::vector<V> words(int n, int base) {\n  std::vector<V>\
    \ w(1);\n  while (n--) {\n    std::vector<V> t;\n    for (auto a : w) {\n    \
    \  a.push_back(0);\n      for (int i = 0; i < base; ++i) {\n        a.back() =\
    \ i;\n        t.push_back(a);\n      }\n    }\n    w.swap(t);\n  }\n  return w;\n\
    }\nstatic int shelf(const V &a, int p, int need) {\n  if (p == (int)a.size())\
    \ {\n    return 0;\n  }\n  int best = 0;\n  for (int x = need; x <= a[p]; ++x)\
    \ {\n    best = std::max(best, x + shelf(a, p + 1, x + 1));\n  }\n  return best;\n\
    }\nstatic int draft(const V &a) {\n  if (a.empty()) {\n    return 0;\n  }\n  int\
    \ best = INT_MIN;\n  for (int j = 0; j < (int)a.size(); ++j) {\n    V b;\n   \
    \ for (int i = 0; i < (int)a.size(); ++i) {\n      if (i != j && i != (j + 1)\
    \ % (int)a.size() && i != (j + (int)a.size() - 1) % (int)a.size()) {\n       \
    \ b.push_back(a[i]);\n      }\n    }\n    best = std::max(best, a[j] + draft(b));\n\
    \  }\n  return best;\n}\nstatic int mult(const V &a, const V &w, int i, int l,\
    \ int r) {\n  return i == (int)w.size() ? 0\n                            : std::max(w[i]\
    \ * a[l] + mult(a, w, i + 1, l + 1, r),\n                                    \
    \   w[i] * a[r - 1] + mult(a, w, i + 1, l, r - 1));\n}\nstatic int quota(const\
    \ std::vector<V> &piles, int rem, int j) {\n  if (j == (int)piles.size()) {\n\
    \    return rem == 0 ? 0 : INT_MIN / 4;\n  }\n  int v = INT_MIN / 4, sum = 0;\n\
    \  for (int c = 0; c <= std::min(rem, (int)piles[j].size()); ++c) {\n    v = std::max(v,\
    \ sum + quota(piles, rem - c, j + 1));\n    if (c < (int)piles[j].size()) {\n\
    \      sum += piles[j][c];\n    }\n  }\n  return v;\n}\nstatic std::optional<int>\
    \ top(const V &a, int k) {\n  using S = std::pair<V, V>;\n  std::set<S> w{{a,\
    \ {}}};\n  for (int j = 0; j < k; ++j) {\n    std::set<S> nxt;\n    for (auto\
    \ [stack, bag] : w) {\n      if (!stack.empty()) {\n        auto p = stack, q\
    \ = bag;\n        q.push_back(p[0]);\n        std::sort(q.begin(), q.end());\n\
    \        p.erase(p.begin());\n        nxt.emplace(p, q);\n      }\n      for (int\
    \ i = 0; i < (int)bag.size(); ++i) {\n        auto p = stack, q = bag;\n     \
    \   p.insert(p.begin(), q[i]);\n        q.erase(q.begin() + i);\n        nxt.emplace(p,\
    \ q);\n      }\n    }\n    w.swap(nxt);\n  }\n  std::optional<int> best;\n  for\
    \ (auto &[p, q] : w) {\n    if (!p.empty() && (!best || *best < p[0])) {\n   \
    \   best = p[0];\n    }\n  }\n  return best;\n}\nint main() {\n  int tests = 0;\n\
    \  std::mt19937 rng(270006);\n  for (int n = 1; n <= 6; ++n) {\n    for (auto\
    \ a : words(n, 3)) {\n      auto s = strict_shelf_harvest(a);\n      int best\
    \ = 0;\n      for (int l = 0; l < n; ++l) {\n        best = std::max(best, shelf(a,\
    \ l, 1));\n      }\n      assert(s.total == best);\n      int sum = 0, last =\
    \ 0;\n      for (int i = 0; i < (int)s.taken.size(); ++i) {\n        assert(last\
    \ < s.taken[i] && s.taken[i] <= a[s.first + i]);\n        last = s.taken[i];\n\
    \        sum += last;\n      }\n      assert(sum == best);\n      ++tests;\n \
    \     auto split = greater_count_stream_split(a);\n      std::array<V, 2> p;\n\
    \      for (int i = 0; i < n; ++i) {\n        V counts(2);\n        for (int j\
    \ = 0; j < 2; ++j) {\n          for (int x : p[j]) {\n            counts[j] +=\
    \ a[x] > a[i];\n          }\n        }\n        int dest = i < 2 ? i\n       \
    \                  : (counts[0] > counts[1]        ? 0\n                     \
    \       : counts[0] < counts[1]      ? 1\n                            : p[0].size()\
    \ <= p[1].size() ? 0\n                                                       \
    \  : 1);\n        p[dest].push_back(i);\n      }\n      assert(split == p);\n\
    \      ++tests;\n      auto plan = same_parity_class_repairs(a);\n      best =\
    \ n + 1;\n      for (int x = 0; x < 5; ++x) {\n        for (int y = 0; y < 5;\
    \ ++y) {\n          if (x != y) {\n            int q = 0;\n            for (int\
    \ i = 0; i < n; ++i) {\n              q += a[i] != (i % 2 ? y : x);\n        \
    \    }\n            best = std::min(best, q);\n          }\n        }\n      }\n\
    \      int mism = 0;\n      for (int i = 0; i < n; ++i) {\n        mism += a[i]\
    \ != (i % 2 ? plan.odd : plan.even);\n      }\n      assert(plan.even != plan.odd\
    \ && plan.changes == mism && best == mism);\n      ++tests;\n      for (int &x\
    \ : a) {\n        --x;\n      }\n      if (n % 3 == 0) {\n        assert(circular_triple_slice_draft(a)\
    \ == draft(a));\n        ++tests;\n      }\n      IncreasingSubrangeEditIndex\
    \ index(a);\n      for (int l = 0; l <= n; ++l) {\n        for (int r = l; r <=\
    \ n; ++r) {\n          int sum = 0, mx = INT_MIN;\n          for (int i = l; i\
    \ < r; ++i) {\n            mx = std::max(mx, a[i]);\n            sum += mx - a[i];\n\
    \          }\n          assert(index.cost(l, r) == sum);\n          ++tests;\n\
    \        }\n      }\n      if (n <= 4) {\n        for (int k = 0; k <= 7; ++k)\
    \ {\n          assert(exact_stack_top_changes(a, k) == top(a, k));\n         \
    \ ++tests;\n        }\n      }\n      for (int q = 0; q < 5; ++q) {\n        int\
    \ m = rng() % (n + 1);\n        V w(m);\n        for (int &x : w) {\n        \
    \  x = (int)(rng() % 9) - 4;\n        }\n        assert(timed_multipliers_end_picks(a,\
    \ w) == mult(a, w, 0, 0, n));\n        ++tests;\n      }\n    }\n  }\n  for (int\
    \ lvl = 0; lvl <= 5; ++lvl) {\n    int n = 1 << lvl;\n    std::vector<std::uint32_t>\
    \ a(n);\n    for (auto &x : a) {\n      x = rng();\n    }\n    AlternatingOrXorLeaves\
    \ seg(a);\n    for (int q = 0; q < 80; ++q) {\n      int pos = rng() % n;\n  \
    \    auto x = rng();\n      a[pos] = x;\n      auto v = seg.assign(pos, x);\n\
    \      auto t = a;\n      bool odd = true;\n      while (t.size() > 1) {\n   \
    \     std::vector<std::uint32_t> b;\n        for (std::size_t i = 0; i < t.size();\
    \ i += 2) {\n          b.push_back(odd ? (t[i] | t[i + 1]) : (t[i] ^ t[i + 1]));\n\
    \        }\n        t.swap(b);\n        odd = !odd;\n      }\n      assert(v ==\
    \ t[0] && seg.value() == v);\n      ++tests;\n    }\n  }\n  for (int q = 0; q\
    \ < 2500; ++q) {\n    int n = rng() % 6;\n    std::vector<V> p(n);\n    int total\
    \ = 0;\n    for (auto &row : p) {\n      row.resize(rng() % 4);\n      total +=\
    \ (int)row.size();\n      for (auto &x : row) {\n        x = (int)(rng() % 13)\
    \ - 6;\n      }\n    }\n    int k = rng() % (total + 3);\n    auto s = ordered_pile_prefix_allocation(p,\
    \ k);\n    assert(bool(s) == (k <= total));\n    if (s) {\n      assert(*s ==\
    \ quota(p, k, 0));\n    }\n    ++tests;\n  }\n  assert(!exact_stack_top_changes({},\
    \ 0) && !exact_stack_top_changes({10}, UINT64_MAX));\n  assert(exact_stack_top_changes({-1,\
    \ -2}, UINT64_MAX) == -1);\n  bool threw = false;\n  try {\n    (void)timed_multipliers_end_picks(V(3,\
    \ INT_MIN), V(3, INT_MIN));\n  } catch (const std::overflow_error &) {\n    threw\
    \ = true;\n  }\n  assert(threw);\n  IncreasingSubrangeEditIndex bounds({INT_MAX,\
    \ INT_MIN});\n  assert(bounds.cost(0, 2) == 4294967295LL);\n  assert(strict_shelf_harvest({INT_MAX,\
    \ INT_MAX}).total == 2LL * INT_MAX - 1);\n  std::cout << tests << \" range edit\
    \ 06 oracle comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StrictShelfHarvest.hpp
  - daily/algorithm/GreaterCountStreamSplit.hpp
  - daily/algorithm/SameParityClassRepairs.hpp
  - daily/algorithm/CircularTripleSliceDraft.hpp
  - daily/algorithm/TimedMultipliersEndPicks.hpp
  - daily/algorithm/IncreasingSubrangeEditIndex.hpp
  - daily/algorithm/AlternatingOrXorLeaves.hpp
  - daily/algorithm/OrderedPilePrefixAllocation.hpp
  - daily/algorithm/ExactStackTopChanges.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_06.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_06.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_06.cpp
- /library/tests/sequence_transforms/range2_06.cpp.html
title: tests/sequence_transforms/range2_06.cpp
---
