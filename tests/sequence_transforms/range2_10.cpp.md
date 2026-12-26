---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingSubsequenceEditIndex.hpp
    title: "\u70B9\u66F4\u65B0\u3084\u4EA4\u63DB\u5F8C\u306E\u4EA4\u4EE3\u7B26\u53F7\
      \u90E8\u5206\u5217\u306E\u6700\u5927\u5024\u3092\u5373\u7B54\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EditableRunStatistics.hpp
    title: "\u4E00\u70B9\u66F4\u65B0\u306E\u5F8C\u306B\u9023\u306E\u6700\u5927\u9577\
      \u3068\u5168\u533A\u9593\u306E\u9023\u6570\u5408\u8A08\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ImmutableRangeCopyView.hpp
    title: "\u56FA\u5B9A\u5143\u5217\u306E\u4EFB\u610F\u533A\u9593\u3092\u4E0A\u66F8\
      \u304D\u8907\u5199\u3057\u3066\u73FE\u5728\u70B9\u3092\u7167\u4F1A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalAndPreimage.hpp
    title: "\u5404\u533A\u9593\u306EAND\u306E\u6307\u5B9A\u304B\u3089\u975E\u8CA0\u6574\
      \u6570\u5217\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalChampionEliminations.hpp
    title: "\u5404\u533A\u9593\u3067\u4E00\u4EBA\u4EE5\u5916\u306E\u751F\u5B58\u70B9\
      \u3092\u6D88\u3057\u3001\u6700\u521D\u306B\u6D88\u3057\u305F\u4EE3\u8868\u3092\
      \u8A18\u9332"
  - icon: ':warning:'
    path: daily/algorithm/LeftmostCapacityAllocation.hpp
    title: "\u8981\u6C42\u3054\u3068\u306B\u53CE\u5BB9\u53EF\u80FD\u306A\u6700\u3082\
      \u5DE6\u306E\u5834\u6240\u3092\u9078\u3073\u6B8B\u91CF\u3092\u66F4\u65B0\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/LineDeliveryPriceUpdates.hpp
    title: "\u5E97\u982D\u4FA1\u683C\u306E\u66F4\u65B0\u5F8C\u306B\u8DDD\u96E2\u8FBC\
      \u307F\u306E\u6700\u5B89\u6599\u91D1\u3068\u5E97\u8217\u3092\u7B54\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MajorityDistrictPartition.hpp
    title: "\u9577\u3055\u5236\u9650\u4E0B\u3067\u6307\u5B9A\u5074\u304C\u512A\u52E2\
      \u3067\u306A\u3044\u533A\u9593\u3092\u6700\u5C11\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RecurrenceRangeAddSum.hpp
    title: "\u4E8C\u6B21\u7DDA\u5F62\u6F38\u5316\u5217\u3092\u533A\u9593\u3078\u52A0\
      \u7B97\u3057\u3066\u7DCF\u548C\u3092\u4FDD\u3064"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MajorityDistrictPartition.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDistrictPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDistrictPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct MajorityDistrictPlan {\n  int failed;\n  std::vector<int>\
    \ ends;\n};\ninline MajorityDistrictPlan majority_district_partition(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"positive width required\");\n  }\n \
    \ int n = static_cast<int>(a.size());\n  std::vector<std::int64_t> pref(n + 1);\n\
    \  std::vector<int> d(n + 1), parent(n + 1);\n  using E = std::tuple<int, std::int64_t,\
    \ int>;\n  std::set<E> set{{0, 0, 0}};\n  for (int i = 1; i <= n; ++i) {\n   \
    \ pref[i] = pref[i - 1] + a[i - 1];\n    int gone = i - k - 1;\n    if (gone >=\
    \ 0) {\n      set.erase({d[gone], pref[gone], gone});\n    }\n    auto [cost,\
    \ s, j] = *set.begin();\n    d[i] = cost + (pref[i] <= s);\n    parent[i] = j;\n\
    \    set.emplace(d[i], pref[i], i);\n  }\n  std::vector<int> ends;\n  for (int\
    \ i = n; i; i = parent[i]) {\n    ends.push_back(i);\n  }\n  std::reverse(ends.begin(),\
    \ ends.end());\n  return {d[n], ends};\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/LineDeliveryPriceUpdates.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineDeliveryPriceUpdates.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineDeliveryPriceUpdates.hpp.html\n\
    #line 5 \"daily/algorithm/LineDeliveryPriceUpdates.hpp\"\n#include <array>\n#line\
    \ 10 \"daily/algorithm/LineDeliveryPriceUpdates.hpp\"\n#include <utility>\n#line\
    \ 12 \"daily/algorithm/LineDeliveryPriceUpdates.hpp\"\n\nnamespace eez::daily\
    \ {\nclass LineDeliveryPriceUpdates {\n  using E = std::pair<std::int64_t, int>;\n\
    \  using B = std::array<E, 2>;\n  static constexpr E inf() {\n    return {std::numeric_limits<std::int64_t>::max(),\
    \ std::numeric_limits<int>::max()};\n  }\n  int n_;\n  std::size_t cap_ = 1;\n\
    \  std::vector<B> t_;\n  void pull(std::size_t p) {\n    for (int s = 0; s < 2;\
    \ ++s) {\n      t_[p][s] = std::min(t_[2 * p][s], t_[2 * p + 1][s]);\n    }\n\
    \  }\n  E query(std::size_t l, std::size_t r, int side) const {\n    E v = inf();\n\
    \    for (l += cap_, r += cap_; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n\
    \        v = std::min(v, t_[l++][side]);\n      }\n      if (r & 1) {\n      \
    \  v = std::min(v, t_[--r][side]);\n      }\n    }\n    return v;\n  }\n  void\
    \ check(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    unknown location\");\n    }\n  }\n\npublic:\n  explicit LineDeliveryPriceUpdates(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    while (cap_ < a.size()) {\n      cap_ *=\
    \ 2;\n    }\n    t_.assign(2 * cap_, B{inf(), inf()});\n    for (int i = 0; i\
    \ < n_; ++i) {\n      t_[cap_ + i] = B{E{std::int64_t(a[i]) - i, i}, E{std::int64_t(a[i])\
    \ + i, i}};\n    }\n    for (std::size_t p = cap_; p-- > 1;) {\n      pull(p);\n\
    \    }\n  }\n  void set(int i, int price) {\n    check(i);\n    std::size_t p\
    \ = cap_ + i;\n    t_[p] = B{E{std::int64_t(price) - i, i}, E{std::int64_t(price)\
    \ + i, i}};\n    while (p > 1) {\n      p /= 2;\n      pull(p);\n    }\n  }\n\
    \  E cheapest(int j) const {\n    check(j);\n    auto l = query(0, j + 1, 0),\
    \ r = query(j, n_, 1);\n    l.first += j;\n    r.first -= j;\n    return std::min(l,\
    \ r);\n  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LeftmostCapacityAllocation.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostCapacityAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostCapacityAllocation.hpp.html\n\
    #line 8 \"daily/algorithm/LeftmostCapacityAllocation.hpp\"\n#include <optional>\n\
    #line 11 \"daily/algorithm/LeftmostCapacityAllocation.hpp\"\n\nnamespace eez::daily\
    \ {\nclass LeftmostCapacityAllocation {\n  int n_;\n  std::size_t cap_ = 1;\n\
    \  std::vector<int> tree_;\n\npublic:\n  explicit LeftmostCapacityAllocation(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int x : a) {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative\
    \ capacity\");\n      }\n    }\n    n_ = static_cast<int>(a.size());\n    while\
    \ (cap_ < a.size()) {\n      cap_ *= 2;\n    }\n    tree_.assign(2 * cap_, -1);\n\
    \    std::copy(a.begin(), a.end(), tree_.begin() + cap_);\n    for (std::size_t\
    \ i = cap_; i-- > 1;) {\n      tree_[i] = std::max(tree_[2 * i], tree_[2 * i +\
    \ 1]);\n    }\n  }\n  std::optional<int> request(int amount) {\n    if (amount\
    \ < 0) {\n      throw std::invalid_argument(\"negative amount\");\n    }\n   \
    \ if (tree_[1] < amount) {\n      return std::nullopt;\n    }\n    std::size_t\
    \ p = 1;\n    while (p < cap_) {\n      p *= 2;\n      if (tree_[p] < amount)\
    \ {\n        ++p;\n      }\n    }\n    int idx = static_cast<int>(p - cap_);\n\
    \    tree_[p] -= amount;\n    while (p > 1) {\n      p /= 2;\n      tree_[p] =\
    \ std::max(tree_[2 * p], tree_[2 * p + 1]);\n    }\n    return idx;\n  }\n  int\
    \ remaining(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid slot\");\n    }\n    return tree_[cap_ + i];\n  }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/IntervalChampionEliminations.hpp\"\n \
    \            // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalChampionEliminations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalChampionEliminations.hpp.html\n\
    #line 11 \"daily/algorithm/IntervalChampionEliminations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ChampionRound {\n  int left, right, champion;\n};\ninline std::vector<int>\
    \ interval_champion_eliminations(int n, const std::vector<ChampionRound> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n < 0) {\n\
    \    throw std::invalid_argument(\"negative count\");\n  }\n  if (n > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"too many positions\");\n  }\n  std::set<int>\
    \ live;\n  for (int i = 0; i < n; ++i) {\n    live.emplace_hint(live.end(), i);\n\
    \  }\n  std::vector<int> by(n, -1);\n  for (auto [l, r, c] : a) {\n    if (l <\
    \ 0 || r > n || l > c || c >= r || by[c] != -1) {\n      throw std::invalid_argument(\"\
    invalid round or eliminated champion\");\n    }\n    for (auto it = live.lower_bound(l);\
    \ it != live.end() && *it < r;) {\n      if (*it == c) {\n        ++it;\n    \
    \  } else {\n        by[*it] = c;\n        it = live.erase(it);\n      }\n   \
    \ }\n  }\n  return by;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ImmutableRangeCopyView.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImmutableRangeCopyView.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImmutableRangeCopyView.hpp.html\n\
    #line 12 \"daily/algorithm/ImmutableRangeCopyView.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RangeCopyValue {\n  int value;\n  std::optional<int> source;\n};\n\
    class ImmutableRangeCopyView {\n  std::vector<int> from_, initial_;\n  std::size_t\
    \ size_ = 1;\n  std::vector<std::pair<std::uint64_t, int>> stamp_;\n  std::uint64_t\
    \ time_ = 0;\n\npublic:\n  ImmutableRangeCopyView(const std::vector<int> &a, const\
    \ std::vector<int> &b)\n      : from_(a), initial_(b) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \      throw std::length_error(\"target too long\");\n    }\n    while (size_\
    \ < b.size()) {\n      size_ *= 2;\n    }\n    stamp_.resize(2 * size_);\n  }\n\
    \  void copy(int src, int dst, int len) {\n    if (src < 0 || dst < 0 || len <\
    \ 0 ||\n        std::int64_t(src) + len > static_cast<std::int64_t>(from_.size())\
    \ ||\n        std::int64_t(dst) + len > static_cast<std::int64_t>(initial_.size()))\
    \ {\n      throw std::out_of_range(\"invalid copy\");\n    }\n    if (!len) {\n\
    \      return;\n    }\n    if (time_ == std::numeric_limits<std::uint64_t>::max())\
    \ {\n      throw std::overflow_error(\"exhausted timestamps\");\n    }\n    auto\
    \ mark = std::pair(++time_, src - dst);\n    for (std::size_t l = size_ + dst,\
    \ r = l + len; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        stamp_[l++]\
    \ = mark;\n      }\n      if (r & 1) {\n        stamp_[--r] = mark;\n      }\n\
    \    }\n  }\n  RangeCopyValue at(int i) const {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= initial_.size()) {\n      throw std::out_of_range(\"invalid point\");\n \
    \   }\n    std::pair<std::uint64_t, int> best{};\n    for (auto p = size_ + i;\
    \ p; p /= 2) {\n      best = std::max(best, stamp_[p]);\n    }\n    if (!best.first)\
    \ {\n      return {initial_[i], std::nullopt};\n    }\n    int j = i + best.second;\n\
    \    return {from_[j], j};\n  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IntervalAndPreimage.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalAndPreimage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalAndPreimage.hpp.html\n\
    #line 11 \"daily/algorithm/IntervalAndPreimage.hpp\"\n\nnamespace eez::daily {\n\
    struct AndObservation {\n  int left, right;\n  std::uint32_t value;\n};\ninline\
    \ std::optional<std::vector<std::uint32_t>>\ninterval_and_preimage(int n, const\
    \ std::vector<AndObservation> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too many\
    \ positions\");\n  }\n  for (auto [l, r, v] : a) {\n    (void)v;\n    if (l <\
    \ 0 || l >= r || r > n) {\n      throw std::invalid_argument(\"invalid interval\"\
    );\n    }\n  }\n  std::vector<std::uint32_t> ans(n);\n  std::vector<int> diff(n\
    \ + 1), zeros(n + 1);\n  for (int bit = 0; bit < 32; ++bit) {\n    auto mask =\
    \ std::uint32_t(1) << bit;\n    std::fill(diff.begin(), diff.end(), 0);\n    for\
    \ (auto [l, r, v] : a) {\n      if (v & mask) {\n        ++diff[l];\n        --diff[r];\n\
    \      }\n    }\n    int active = 0;\n    zeros[0] = 0;\n    for (int i = 0; i\
    \ < n; ++i) {\n      active += diff[i];\n      if (active) {\n        ans[i] |=\
    \ mask;\n      }\n      zeros[i + 1] = zeros[i] + !active;\n    }\n    for (auto\
    \ [l, r, v] : a) {\n      if (!(v & mask) && zeros[l] == zeros[r]) {\n       \
    \ return std::nullopt;\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/EditableRunStatistics.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRunStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRunStatistics.hpp.html\n\
    #line 7 \"daily/algorithm/EditableRunStatistics.hpp\"\n#include <iterator>\n#line\
    \ 12 \"daily/algorithm/EditableRunStatistics.hpp\"\n\nnamespace eez::daily {\n\
    class EditableRunStatistics {\n  std::vector<int> a_;\n  std::set<int> cuts_;\n\
    \  std::multiset<int> lengths_;\n  std::int64_t total_ = 0;\n  void change(int\
    \ p, bool boundary) {\n    int n = static_cast<int>(a_.size());\n    if (p <=\
    \ 0 || p >= n) {\n      return;\n    }\n    auto it = cuts_.lower_bound(p);\n\
    \    if ((*it == p) == boundary) {\n      return;\n    }\n    auto weight = std::int64_t(p)\
    \ * (n - p);\n    if (boundary) {\n      int r = *it, l = *std::prev(it);\n  \
    \    lengths_.erase(lengths_.find(r - l));\n      lengths_.insert(p - l);\n  \
    \    lengths_.insert(r - p);\n      cuts_.insert(it, p);\n      total_ += weight;\n\
    \    } else {\n      int l = *std::prev(it), r = *std::next(it);\n      lengths_.erase(lengths_.find(p\
    \ - l));\n      lengths_.erase(lengths_.find(r - p));\n      lengths_.insert(r\
    \ - l);\n      cuts_.erase(it);\n      total_ -= weight;\n    }\n  }\n\npublic:\n\
    \  explicit EditableRunStatistics(const std::vector<int> &a) : a_(a) {\n    if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \      throw std::length_error(\"sequence too long\");\n    }\n    if (a.size()\
    \ > 3000000) {\n      throw std::length_error(\"run-count sum domain exceeded\"\
    );\n    }\n    int n = static_cast<int>(a.size());\n    cuts_ = {0, n};\n    total_\
    \ = std::int64_t(n) * (n + 1) / 2;\n    if (n) {\n      lengths_.insert(n);\n\
    \    }\n    for (int i = 1; i < n; ++i) {\n      if (a[i - 1] != a[i]) {\n   \
    \     change(i, true);\n      }\n    }\n  }\n  void set(int i, int x) {\n    if\
    \ (i < 0 || static_cast<std::size_t>(i) >= a_.size()) {\n      throw std::out_of_range(\"\
    invalid position\");\n    }\n    a_[i] = x;\n    if (i) {\n      change(i, a_[i\
    \ - 1] != x);\n    }\n    if (i + 1 < static_cast<int>(a_.size())) {\n      change(i\
    \ + 1, x != a_[i + 1]);\n    }\n  }\n  int longest() const { return lengths_.empty()\
    \ ? 0 : *lengths_.rbegin(); }\n  std::int64_t all_subarray_runs() const { return\
    \ total_; }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RecurrenceRangeAddSum.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurrenceRangeAddSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecurrenceRangeAddSum.hpp.html\n\
    #line 11 \"daily/algorithm/RecurrenceRangeAddSum.hpp\"\n\nnamespace eez::daily\
    \ {\nclass RecurrenceRangeAddSum {\n  using B = std::array<int, 2>;\n  int n_,\
    \ m_;\n  std::vector<B> basis_, prefix_, lazy_;\n  std::vector<int> tree_;\n \
    \ int norm(std::int64_t v) const {\n    v %= m_;\n    return static_cast<int>(v\
    \ < 0 ? v + m_ : v);\n  }\n  int dot(B a, B b) const {\n    return static_cast<int>((std::int64_t(a[0])\
    \ * b[0] + std::int64_t(a[1]) * b[1]) % m_);\n  }\n  void plus(B &a, B b) {\n\
    \    for (int s = 0; s < 2; ++s) {\n      a[s] = norm(std::int64_t(a[s]) + b[s]);\n\
    \    }\n  }\n  B shift(B e, int d) const { return {dot(e, basis_[d]), dot(e, basis_[d\
    \ + 1])}; }\n  void apply(std::size_t p, int l, int r, B v) {\n    tree_[p] =\
    \ norm(std::int64_t(tree_[p]) + dot(v, prefix_[r - l]));\n    plus(lazy_[p], v);\n\
    \  }\n  void push(std::size_t p, int l, int r) {\n    if (r - l <= 1 || (!lazy_[p][0]\
    \ && !lazy_[p][1])) {\n      return;\n    }\n    int m = l + (r - l) / 2;\n  \
    \  apply(2 * p, l, m, lazy_[p]);\n    apply(2 * p + 1, m, r, shift(lazy_[p], m\
    \ - l));\n    lazy_[p] = {0, 0};\n  }\n  void pull(std::size_t p) { tree_[p] =\
    \ norm(std::int64_t(tree_[2 * p]) + tree_[2 * p + 1]); }\n  void build(std::size_t\
    \ p, int l, int r, const std::vector<int> &a) {\n    if (r - l == 1) {\n     \
    \ tree_[p] = norm(a[l]);\n      return;\n    }\n    int m = l + (r - l) / 2;\n\
    \    build(2 * p, l, m, a);\n    build(2 * p + 1, m, r, a);\n    pull(p);\n  }\n\
    \  void update(std::size_t p, int l, int r, int ql, int qr, B v) {\n    if (qr\
    \ <= l || r <= ql) {\n      return;\n    }\n    if (ql <= l && r <= qr) {\n  \
    \    apply(p, l, r, shift(v, l - ql));\n      return;\n    }\n    push(p, l, r);\n\
    \    int m = l + (r - l) / 2;\n    update(2 * p, l, m, ql, qr, v);\n    update(2\
    \ * p + 1, m, r, ql, qr, v);\n    pull(p);\n  }\n  int query(std::size_t p, int\
    \ l, int r, int ql, int qr) {\n    if (qr <= l || r <= ql) {\n      return 0;\n\
    \    }\n    if (ql <= l && r <= qr) {\n      return tree_[p];\n    }\n    push(p,\
    \ l, r);\n    int m = l + (r - l) / 2;\n    return norm(std::int64_t(query(2 *\
    \ p, l, m, ql, qr)) + query(2 * p + 1, m, r, ql, qr));\n  }\n  void check(int\
    \ l, int r) const {\n    if (l < 0 || l > r || r > n_) {\n      throw std::out_of_range(\"\
    invalid interval\");\n    }\n  }\n\npublic:\n  RecurrenceRangeAddSum(const std::vector<int>\
    \ &a, int u, int v, int mod) : m_(mod) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (m_ <= 0) {\n      throw std::invalid_argument(\"nonpositive modulus\");\n \
    \   }\n    n_ = static_cast<int>(a.size());\n    basis_.resize(a.size() + 2);\n\
    \    prefix_.resize(a.size() + 1);\n    basis_[0] = {1 % m_, 0};\n    basis_[1]\
    \ = {0, 1 % m_};\n    int cu = norm(u), cv = norm(v);\n    for (int i = 0; i <\
    \ n_; ++i) {\n      for (int s = 0; s < 2; ++s) {\n        basis_[i + 2][s] =\
    \ dot({cu, cv}, {basis_[i][s], basis_[i + 1][s]});\n      }\n      prefix_[i +\
    \ 1] = prefix_[i];\n      plus(prefix_[i + 1], basis_[i]);\n    }\n    if (n_)\
    \ {\n      tree_.resize(4 * a.size());\n      lazy_.resize(4 * a.size());\n  \
    \    build(1, 0, n_, a);\n    }\n  }\n  void add(int l, int r, int first, int\
    \ second) {\n    check(l, r);\n    if (l < r) {\n      update(1, 0, n_, l, r,\
    \ {norm(first), norm(second)});\n    }\n  }\n  int sum(int l, int r) {\n    check(l,\
    \ r);\n    return l == r ? 0 : query(1, 0, n_, l, r);\n  }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/AlternatingSubsequenceEditIndex.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSubsequenceEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSubsequenceEditIndex.hpp.html\n\
    #line 11 \"daily/algorithm/AlternatingSubsequenceEditIndex.hpp\"\n\nnamespace\
    \ eez::daily {\nclass AlternatingSubsequenceEditIndex {\n  using L = std::int64_t;\n\
    \  using B = std::array<std::array<L, 2>, 2>;\n  static constexpr L neg = std::numeric_limits<L>::min();\n\
    \  int n_;\n  std::size_t cap_ = 1;\n  std::vector<int> a_;\n  std::vector<B>\
    \ tree_;\n  static B identity() { return {std::array<L, 2>{0, neg}, std::array<L,\
    \ 2>{neg, 0}}; }\n  static B leaf(int x) { return {std::array<L, 2>{0, x}, std::array<L,\
    \ 2>{-L(x), 0}}; }\n  static B combine(const B &a, const B &b) {\n    B c;\n \
    \   for (int i = 0; i < 2; ++i) {\n      for (int j = 0; j < 2; ++j) {\n     \
    \   c[i][j] = neg;\n        for (int k = 0; k < 2; ++k) {\n          if (a[i][k]\
    \ != neg && b[k][j] != neg) {\n            c[i][j] = std::max(c[i][j], a[i][k]\
    \ + b[k][j]);\n          }\n        }\n      }\n    }\n    return c;\n  }\n  void\
    \ point(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid point\");\n    }\n  }\n\npublic:\n  explicit AlternatingSubsequenceEditIndex(const\
    \ std::vector<int> &a) : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    while (cap_ < a.size()) {\n      cap_ *=\
    \ 2;\n    }\n    tree_.assign(2 * cap_, identity());\n    for (int i = 0; i <\
    \ n_; ++i) {\n      tree_[cap_ + i] = leaf(a[i]);\n    }\n    for (std::size_t\
    \ i = cap_; i-- > 1;) {\n      tree_[i] = combine(tree_[2 * i], tree_[2 * i +\
    \ 1]);\n    }\n  }\n  void set(int i, int x) {\n    point(i);\n    a_[i] = x;\n\
    \    std::size_t p = cap_ + i;\n    tree_[p] = leaf(x);\n    while (p > 1) {\n\
    \      p /= 2;\n      tree_[p] = combine(tree_[2 * p], tree_[2 * p + 1]);\n  \
    \  }\n  }\n  void swap_points(int i, int j) {\n    point(i);\n    point(j);\n\
    \    int x = a_[i], y = a_[j];\n    set(i, y);\n    set(j, x);\n  }\n  L best(int\
    \ l, int r) const {\n    if (l < 0 || l > r || r > n_) {\n      throw std::out_of_range(\"\
    invalid range\");\n    }\n    B left = identity(), right = identity();\n    for\
    \ (std::size_t a = cap_ + l, b = cap_ + r; a < b; a /= 2, b /= 2) {\n      if\
    \ (a & 1) {\n        left = combine(left, tree_[a++]);\n      }\n      if (b &\
    \ 1) {\n        right = combine(tree_[--b], right);\n      }\n    }\n    auto\
    \ v = combine(left, right);\n    return std::max(v[0][0], v[0][1]);\n  }\n};\n\
    } // namespace eez::daily\n#line 10 \"tests/sequence_transforms/range2_10.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nusing U = std::uint32_t;\nstatic int districts(const\
    \ V &a, int k) {\n  int n = (int)a.size(), ans = n;\n  for (int mask = 0; mask\
    \ < (1 << n); ++mask) {\n    int left = 0, cost = 0;\n    L s = 0;\n    bool ok\
    \ = true;\n    for (int i = 0; i < n; ++i) {\n      ++left;\n      s += a[i];\n\
    \      if (i + 1 == n || (mask >> i & 1)) {\n        ok &= left <= k;\n      \
    \  cost += s <= 0;\n        left = 0;\n        s = 0;\n      }\n    }\n    if\
    \ (ok) {\n      ans = std::min(ans, cost);\n    }\n  }\n  return ans;\n}\nstatic\
    \ L alt(const V &a, int l, int r) {\n  L best = 0;\n  for (int mask = 0; mask\
    \ < (1 << (r - l)); ++mask) {\n    L s = 0;\n    int sign = 1;\n    for (int i\
    \ = l; i < r; ++i) {\n      if (mask >> (i - l) & 1) {\n        s += L(sign) *\
    \ a[i];\n        sign = -sign;\n      }\n    }\n    best = std::max(best, s);\n\
    \  }\n  return best;\n}\nstatic std::optional<std::vector<U>> andbrute(int n,\
    \ const std::vector<AndObservation> &obs) {\n  bool found = false;\n  std::vector<U>\
    \ minimum(n, 3), w(n);\n  for (int mask = 0; mask < (1 << (2 * n)); ++mask) {\n\
    \    for (int i = 0; i < n; ++i) {\n      w[i] = U((mask >> (2 * i)) & 3);\n \
    \   }\n    bool ok = true;\n    for (auto [l, r, x] : obs) {\n      U v = 3;\n\
    \      for (int j = l; j < r; ++j) {\n        v &= w[j];\n      }\n      ok &=\
    \ v == x;\n    }\n    if (ok) {\n      found = true;\n      for (int i = 0; i\
    \ < n; ++i) {\n        minimum[i] &= w[i];\n      }\n    }\n  }\n  if (!found)\
    \ {\n    return {};\n  }\n  return minimum;\n}\nstatic std::pair<int, L> runbrute(const\
    \ V &a) {\n  int n = (int)a.size(), best = 0;\n  L cnt = 0;\n  for (int l = 0;\
    \ l < n; ++l) {\n    int blocks = 0, length = 0;\n    for (int r = l; r < n; ++r)\
    \ {\n      if (r == l || a[r - 1] != a[r]) {\n        ++blocks;\n        length\
    \ = 0;\n      }\n      best = std::max(best, ++length);\n      cnt += blocks;\n\
    \    }\n  }\n  return {best, cnt};\n}\nstatic int mod(L x, int m) { return int((x\
    \ % m + m) % m); }\nint main() {\n  int cnt = 0;\n  std::mt19937 gen(9122181);\n\
    \  for (int rep = 0; rep < 450; ++rep) {\n    int n = int(gen() % 9), k = int(gen()\
    \ % 10) + 1;\n    V a(n);\n    for (auto &x : a) {\n      x = int(gen() % 11)\
    \ - 5;\n    }\n    auto p = majority_district_partition(a, k);\n    assert(p.failed\
    \ == districts(a, k));\n    int l = 0, cost = 0;\n    for (int r : p.ends) {\n\
    \      assert(l < r && r <= n && r - l <= k);\n      cost += std::accumulate(a.begin()\
    \ + l, a.begin() + r, L(0)) <= 0;\n      l = r;\n    }\n    assert(l == n && cost\
    \ == p.failed);\n    ++cnt;\n    LineDeliveryPriceUpdates lp(a);\n    EditableRunStatistics\
    \ rs(a);\n    AlternatingSubsequenceEditIndex as(a);\n    for (int t = 0; t <\
    \ 18; ++t) {\n      if (n) {\n        int i = gen() % n, j = gen() % n;\n    \
    \    if (t % 3 == 0) {\n          std::swap(a[i], a[j]);\n          as.swap_points(i,\
    \ j);\n          lp.set(i, a[i]);\n          lp.set(j, a[j]);\n          rs.set(i,\
    \ a[i]);\n          rs.set(j, a[j]);\n        } else {\n          a[i] = t ==\
    \ 5 ? INT_MIN : t == 9 ? INT_MAX : int(gen() % 13) - 6;\n          as.set(i, a[i]);\n\
    \          lp.set(i, a[i]);\n          rs.set(i, a[i]);\n        }\n        for\
    \ (int pos = 0; pos < n; ++pos) {\n          std::pair<L, int> best = {LLONG_MAX,\
    \ 0};\n          for (int j2 = 0; j2 < n; ++j2) {\n            best = std::min(best,\
    \ std::pair<L, int>{L(a[j2]) + std::abs(pos - j2), j2});\n          }\n      \
    \    assert(lp.cheapest(pos) == best);\n          ++cnt;\n        }\n      }\n\
    \      auto bb = runbrute(a);\n      assert(bb.first == rs.longest() && bb.second\
    \ == rs.all_subarray_runs());\n      ++cnt;\n      int i = int(gen() % (n + 1)),\
    \ j = int(gen() % (n + 1));\n      if (i > j) {\n        std::swap(i, j);\n  \
    \    }\n      assert(as.best(i, j) == alt(a, i, j));\n      ++cnt;\n    }\n  \
    \  V cap(n);\n    for (auto &x : cap) {\n      x = gen() % 10;\n    }\n    LeftmostCapacityAllocation\
    \ al(cap);\n    for (int t = 0; t < 18; ++t) {\n      int take = t % 4 == 0 ?\
    \ 0 : int(gen() % 12);\n      auto it = std::find_if(cap.begin(), cap.end(), [&](int\
    \ x) { return x >= take; });\n      std::optional<int> correct;\n      if (it\
    \ != cap.end()) {\n        correct = int(it - cap.begin());\n        *it -= take;\n\
    \      }\n      assert(al.request(take) == correct);\n      for (int i = 0; i\
    \ < n; ++i) {\n        assert(al.remaining(i) == cap[i]);\n      }\n      ++cnt;\n\
    \    }\n    V by(n, -1);\n    std::vector<ChampionRound> rounds;\n    if (n) {\n\
    \      for (int t = 0; t < 10; ++t) {\n        V live;\n        for (int i = 0;\
    \ i < n; ++i) {\n          if (by[i] == -1) {\n            live.push_back(i);\n\
    \          }\n        }\n        int c = live[gen() % live.size()], ll = int(gen()\
    \ % (c + 1)),\n            rr = c + 1 + int(gen() % (n - c));\n        rounds.push_back({ll,\
    \ rr, c});\n        for (int i = ll; i < rr; ++i) {\n          if (i != c && by[i]\
    \ < 0) {\n            by[i] = c;\n          }\n        }\n        assert(interval_champion_eliminations(n,\
    \ rounds) == by);\n        ++cnt;\n      }\n    } else {\n      assert(interval_champion_eliminations(0,\
    \ {}).empty());\n      ++cnt;\n    }\n    int m = int(gen() % 10);\n    V src(m),\
    \ dest(n), origin(n, -1);\n    for (auto &x : src) {\n      x = int(gen() % 5);\n\
    \    }\n    for (auto &x : dest) {\n      x = int(gen() % 5);\n    }\n    ImmutableRangeCopyView\
    \ cv(src, dest);\n    for (int t = 0; t < 12; ++t) {\n      int len = int(gen()\
    \ % (std::min(n, m) + 1)), from = int(gen() % (m - len + 1)),\n          to =\
    \ int(gen() % (n - len + 1));\n      cv.copy(from, to, len);\n      for (int j\
    \ = 0; j < len; ++j) {\n        dest[to + j] = src[from + j];\n        origin[to\
    \ + j] = from + j;\n      }\n      for (int i = 0; i < n; ++i) {\n        auto\
    \ v = cv.at(i);\n        assert(v.value == dest[i] && v.source.value_or(-1) ==\
    \ origin[i]);\n        ++cnt;\n      }\n    }\n    int sn = gen() % 5;\n    std::vector<AndObservation>\
    \ obs;\n    if (sn) {\n      for (int f = 0; f < 6; ++f) {\n        int left =\
    \ gen() % sn, right = left + 1 + gen() % (sn - left);\n        obs.push_back({left,\
    \ right, U(gen() % 4)});\n        assert(interval_and_preimage(sn, obs) == andbrute(sn,\
    \ obs));\n        ++cnt;\n      }\n    } else {\n      assert(interval_and_preimage(sn,\
    \ obs) == andbrute(sn, obs));\n      ++cnt;\n    }\n  }\n  for (int m : {1, 4,\
    \ 7, 1000000007, INT_MAX}) {\n    for (int rep = 0; rep < 75; ++rep) {\n     \
    \ int n = int(gen() % 14);\n      int u = rep % 6 == 0 ? INT_MIN : int(gen() %\
    \ 13) - 6,\n          v = rep % 5 == 0 ? INT_MAX : int(gen() % 13) - 6;\n    \
    \  V a(n);\n      for (int &i : a) {\n        i = int(gen() % 17) - 8;\n     \
    \ }\n      RecurrenceRangeAddSum rs(a, u, v, m);\n      for (int &x : a) {\n \
    \       x = mod(x, m);\n      }\n      for (int t = 0; t < 15; ++t) {\n      \
    \  int l = int(gen() % (n + 1)), r = int(gen() % (n + 1));\n        if (l > r)\
    \ {\n          std::swap(l, r);\n        }\n        int first = t % 4 == 0 ? INT_MAX\
    \ : int(gen() % 19) - 9,\n            second = t % 5 == 0 ? INT_MIN : int(gen()\
    \ % 19) - 9;\n        rs.add(l, r, first, second);\n        int f = mod(first,\
    \ m), g = mod(second, m);\n        for (int j = l; j < r; ++j) {\n          a[j]\
    \ = mod(L(a[j]) + f, m);\n          int h = mod(L(mod(u, m)) * f + L(mod(v, m))\
    \ * g, m);\n          f = g;\n          g = h;\n        }\n        for (int j\
    \ = 0; j <= n; ++j) {\n          int k = j + gen() % (n - j + 1);\n          assert(rs.sum(j,\
    \ k) == mod(std::accumulate(a.begin() + j, a.begin() + k, L(0)), m));\n      \
    \    ++cnt;\n        }\n      }\n    }\n  }\n  assert(interval_and_preimage(2,\
    \ {{0, 2, U(1) << 31}}).value() == std::vector<U>(2, U(1) << 31));\n  bool e =\
    \ false;\n  try {\n    interval_champion_eliminations(3, {{0, 3, 1}, {0, 2, 0}});\n\
    \  } catch (const std::invalid_argument &) {\n    e = true;\n  }\n  assert(e);\n\
    \  assert(majority_district_partition({INT_MIN, INT_MAX}, INT_MAX).failed == 1);\n\
    \  cnt += 3;\n  std::cout << cnt << \" range edit 10 oracle comparisons passed\\\
    n\";\n}\n"
  code: "#include \"daily/algorithm/MajorityDistrictPartition.hpp\"\n#include \"daily/algorithm/LineDeliveryPriceUpdates.hpp\"\
    \n#include \"daily/algorithm/LeftmostCapacityAllocation.hpp\"\n#include \"daily/algorithm/IntervalChampionEliminations.hpp\"\
    \n#include \"daily/algorithm/ImmutableRangeCopyView.hpp\"\n#include \"daily/algorithm/IntervalAndPreimage.hpp\"\
    \n#include \"daily/algorithm/EditableRunStatistics.hpp\"\n#include \"daily/algorithm/RecurrenceRangeAddSum.hpp\"\
    \n#include \"daily/algorithm/AlternatingSubsequenceEditIndex.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    using namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using U = std::uint32_t;\nstatic int districts(const V &a, int k) {\n  int n =\
    \ (int)a.size(), ans = n;\n  for (int mask = 0; mask < (1 << n); ++mask) {\n \
    \   int left = 0, cost = 0;\n    L s = 0;\n    bool ok = true;\n    for (int i\
    \ = 0; i < n; ++i) {\n      ++left;\n      s += a[i];\n      if (i + 1 == n ||\
    \ (mask >> i & 1)) {\n        ok &= left <= k;\n        cost += s <= 0;\n    \
    \    left = 0;\n        s = 0;\n      }\n    }\n    if (ok) {\n      ans = std::min(ans,\
    \ cost);\n    }\n  }\n  return ans;\n}\nstatic L alt(const V &a, int l, int r)\
    \ {\n  L best = 0;\n  for (int mask = 0; mask < (1 << (r - l)); ++mask) {\n  \
    \  L s = 0;\n    int sign = 1;\n    for (int i = l; i < r; ++i) {\n      if (mask\
    \ >> (i - l) & 1) {\n        s += L(sign) * a[i];\n        sign = -sign;\n   \
    \   }\n    }\n    best = std::max(best, s);\n  }\n  return best;\n}\nstatic std::optional<std::vector<U>>\
    \ andbrute(int n, const std::vector<AndObservation> &obs) {\n  bool found = false;\n\
    \  std::vector<U> minimum(n, 3), w(n);\n  for (int mask = 0; mask < (1 << (2 *\
    \ n)); ++mask) {\n    for (int i = 0; i < n; ++i) {\n      w[i] = U((mask >> (2\
    \ * i)) & 3);\n    }\n    bool ok = true;\n    for (auto [l, r, x] : obs) {\n\
    \      U v = 3;\n      for (int j = l; j < r; ++j) {\n        v &= w[j];\n   \
    \   }\n      ok &= v == x;\n    }\n    if (ok) {\n      found = true;\n      for\
    \ (int i = 0; i < n; ++i) {\n        minimum[i] &= w[i];\n      }\n    }\n  }\n\
    \  if (!found) {\n    return {};\n  }\n  return minimum;\n}\nstatic std::pair<int,\
    \ L> runbrute(const V &a) {\n  int n = (int)a.size(), best = 0;\n  L cnt = 0;\n\
    \  for (int l = 0; l < n; ++l) {\n    int blocks = 0, length = 0;\n    for (int\
    \ r = l; r < n; ++r) {\n      if (r == l || a[r - 1] != a[r]) {\n        ++blocks;\n\
    \        length = 0;\n      }\n      best = std::max(best, ++length);\n      cnt\
    \ += blocks;\n    }\n  }\n  return {best, cnt};\n}\nstatic int mod(L x, int m)\
    \ { return int((x % m + m) % m); }\nint main() {\n  int cnt = 0;\n  std::mt19937\
    \ gen(9122181);\n  for (int rep = 0; rep < 450; ++rep) {\n    int n = int(gen()\
    \ % 9), k = int(gen() % 10) + 1;\n    V a(n);\n    for (auto &x : a) {\n     \
    \ x = int(gen() % 11) - 5;\n    }\n    auto p = majority_district_partition(a,\
    \ k);\n    assert(p.failed == districts(a, k));\n    int l = 0, cost = 0;\n  \
    \  for (int r : p.ends) {\n      assert(l < r && r <= n && r - l <= k);\n    \
    \  cost += std::accumulate(a.begin() + l, a.begin() + r, L(0)) <= 0;\n      l\
    \ = r;\n    }\n    assert(l == n && cost == p.failed);\n    ++cnt;\n    LineDeliveryPriceUpdates\
    \ lp(a);\n    EditableRunStatistics rs(a);\n    AlternatingSubsequenceEditIndex\
    \ as(a);\n    for (int t = 0; t < 18; ++t) {\n      if (n) {\n        int i =\
    \ gen() % n, j = gen() % n;\n        if (t % 3 == 0) {\n          std::swap(a[i],\
    \ a[j]);\n          as.swap_points(i, j);\n          lp.set(i, a[i]);\n      \
    \    lp.set(j, a[j]);\n          rs.set(i, a[i]);\n          rs.set(j, a[j]);\n\
    \        } else {\n          a[i] = t == 5 ? INT_MIN : t == 9 ? INT_MAX : int(gen()\
    \ % 13) - 6;\n          as.set(i, a[i]);\n          lp.set(i, a[i]);\n       \
    \   rs.set(i, a[i]);\n        }\n        for (int pos = 0; pos < n; ++pos) {\n\
    \          std::pair<L, int> best = {LLONG_MAX, 0};\n          for (int j2 = 0;\
    \ j2 < n; ++j2) {\n            best = std::min(best, std::pair<L, int>{L(a[j2])\
    \ + std::abs(pos - j2), j2});\n          }\n          assert(lp.cheapest(pos)\
    \ == best);\n          ++cnt;\n        }\n      }\n      auto bb = runbrute(a);\n\
    \      assert(bb.first == rs.longest() && bb.second == rs.all_subarray_runs());\n\
    \      ++cnt;\n      int i = int(gen() % (n + 1)), j = int(gen() % (n + 1));\n\
    \      if (i > j) {\n        std::swap(i, j);\n      }\n      assert(as.best(i,\
    \ j) == alt(a, i, j));\n      ++cnt;\n    }\n    V cap(n);\n    for (auto &x :\
    \ cap) {\n      x = gen() % 10;\n    }\n    LeftmostCapacityAllocation al(cap);\n\
    \    for (int t = 0; t < 18; ++t) {\n      int take = t % 4 == 0 ? 0 : int(gen()\
    \ % 12);\n      auto it = std::find_if(cap.begin(), cap.end(), [&](int x) { return\
    \ x >= take; });\n      std::optional<int> correct;\n      if (it != cap.end())\
    \ {\n        correct = int(it - cap.begin());\n        *it -= take;\n      }\n\
    \      assert(al.request(take) == correct);\n      for (int i = 0; i < n; ++i)\
    \ {\n        assert(al.remaining(i) == cap[i]);\n      }\n      ++cnt;\n    }\n\
    \    V by(n, -1);\n    std::vector<ChampionRound> rounds;\n    if (n) {\n    \
    \  for (int t = 0; t < 10; ++t) {\n        V live;\n        for (int i = 0; i\
    \ < n; ++i) {\n          if (by[i] == -1) {\n            live.push_back(i);\n\
    \          }\n        }\n        int c = live[gen() % live.size()], ll = int(gen()\
    \ % (c + 1)),\n            rr = c + 1 + int(gen() % (n - c));\n        rounds.push_back({ll,\
    \ rr, c});\n        for (int i = ll; i < rr; ++i) {\n          if (i != c && by[i]\
    \ < 0) {\n            by[i] = c;\n          }\n        }\n        assert(interval_champion_eliminations(n,\
    \ rounds) == by);\n        ++cnt;\n      }\n    } else {\n      assert(interval_champion_eliminations(0,\
    \ {}).empty());\n      ++cnt;\n    }\n    int m = int(gen() % 10);\n    V src(m),\
    \ dest(n), origin(n, -1);\n    for (auto &x : src) {\n      x = int(gen() % 5);\n\
    \    }\n    for (auto &x : dest) {\n      x = int(gen() % 5);\n    }\n    ImmutableRangeCopyView\
    \ cv(src, dest);\n    for (int t = 0; t < 12; ++t) {\n      int len = int(gen()\
    \ % (std::min(n, m) + 1)), from = int(gen() % (m - len + 1)),\n          to =\
    \ int(gen() % (n - len + 1));\n      cv.copy(from, to, len);\n      for (int j\
    \ = 0; j < len; ++j) {\n        dest[to + j] = src[from + j];\n        origin[to\
    \ + j] = from + j;\n      }\n      for (int i = 0; i < n; ++i) {\n        auto\
    \ v = cv.at(i);\n        assert(v.value == dest[i] && v.source.value_or(-1) ==\
    \ origin[i]);\n        ++cnt;\n      }\n    }\n    int sn = gen() % 5;\n    std::vector<AndObservation>\
    \ obs;\n    if (sn) {\n      for (int f = 0; f < 6; ++f) {\n        int left =\
    \ gen() % sn, right = left + 1 + gen() % (sn - left);\n        obs.push_back({left,\
    \ right, U(gen() % 4)});\n        assert(interval_and_preimage(sn, obs) == andbrute(sn,\
    \ obs));\n        ++cnt;\n      }\n    } else {\n      assert(interval_and_preimage(sn,\
    \ obs) == andbrute(sn, obs));\n      ++cnt;\n    }\n  }\n  for (int m : {1, 4,\
    \ 7, 1000000007, INT_MAX}) {\n    for (int rep = 0; rep < 75; ++rep) {\n     \
    \ int n = int(gen() % 14);\n      int u = rep % 6 == 0 ? INT_MIN : int(gen() %\
    \ 13) - 6,\n          v = rep % 5 == 0 ? INT_MAX : int(gen() % 13) - 6;\n    \
    \  V a(n);\n      for (int &i : a) {\n        i = int(gen() % 17) - 8;\n     \
    \ }\n      RecurrenceRangeAddSum rs(a, u, v, m);\n      for (int &x : a) {\n \
    \       x = mod(x, m);\n      }\n      for (int t = 0; t < 15; ++t) {\n      \
    \  int l = int(gen() % (n + 1)), r = int(gen() % (n + 1));\n        if (l > r)\
    \ {\n          std::swap(l, r);\n        }\n        int first = t % 4 == 0 ? INT_MAX\
    \ : int(gen() % 19) - 9,\n            second = t % 5 == 0 ? INT_MIN : int(gen()\
    \ % 19) - 9;\n        rs.add(l, r, first, second);\n        int f = mod(first,\
    \ m), g = mod(second, m);\n        for (int j = l; j < r; ++j) {\n          a[j]\
    \ = mod(L(a[j]) + f, m);\n          int h = mod(L(mod(u, m)) * f + L(mod(v, m))\
    \ * g, m);\n          f = g;\n          g = h;\n        }\n        for (int j\
    \ = 0; j <= n; ++j) {\n          int k = j + gen() % (n - j + 1);\n          assert(rs.sum(j,\
    \ k) == mod(std::accumulate(a.begin() + j, a.begin() + k, L(0)), m));\n      \
    \    ++cnt;\n        }\n      }\n    }\n  }\n  assert(interval_and_preimage(2,\
    \ {{0, 2, U(1) << 31}}).value() == std::vector<U>(2, U(1) << 31));\n  bool e =\
    \ false;\n  try {\n    interval_champion_eliminations(3, {{0, 3, 1}, {0, 2, 0}});\n\
    \  } catch (const std::invalid_argument &) {\n    e = true;\n  }\n  assert(e);\n\
    \  assert(majority_district_partition({INT_MIN, INT_MAX}, INT_MAX).failed == 1);\n\
    \  cnt += 3;\n  std::cout << cnt << \" range edit 10 oracle comparisons passed\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/MajorityDistrictPartition.hpp
  - daily/algorithm/LineDeliveryPriceUpdates.hpp
  - daily/algorithm/LeftmostCapacityAllocation.hpp
  - daily/algorithm/IntervalChampionEliminations.hpp
  - daily/algorithm/ImmutableRangeCopyView.hpp
  - daily/algorithm/IntervalAndPreimage.hpp
  - daily/algorithm/EditableRunStatistics.hpp
  - daily/algorithm/RecurrenceRangeAddSum.hpp
  - daily/algorithm/AlternatingSubsequenceEditIndex.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_10.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_10.cpp
- /library/tests/sequence_transforms/range2_10.cpp.html
title: tests/sequence_transforms/range2_10.cpp
---
