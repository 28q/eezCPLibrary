---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CommonSumCoarsening.hpp
    title: "\u4E21\u5217\u306E\u96A3\u63A5\u548C\u3092\u307E\u3068\u3081\u3066\u6700\
      \u5927\u9577\u306E\u540C\u4E00\u5217\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FibonacciArgumentRangeShifts.hpp
    title: "\u6DFB\u5B57\u5217\u3078\u533A\u9593\u52A0\u7B97\u3057\u3066\u30D5\u30A3\
      \u30DC\u30CA\u30C3\u30C1\u5024\u306E\u533A\u9593\u548C\u3092\u7B54\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LimitedWinterModeChanges.hpp
    title: "\u6307\u5B9A\u5FC5\u9808\u4F4D\u7F6E\u3092\u542B\u3080\u4E8C\u5024\u5217\
      \u30671\u306E\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u306E\u6700\u5C0F\u5909\u5316\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/LongestRunRemovalTrace.hpp
    title: "\u6700\u5927\u9577\u306E\u6975\u5927\u540C\u5024\u533A\u9593\u3092\u6700\
      \u5DE6\u512A\u5148\u3067\u53CD\u5FA9\u524A\u9664\u3059\u308B\u9806\u5E8F"
  - icon: ':warning:'
    path: daily/algorithm/NeighborSupportedPeakFillCount.hpp
    title: "\u3069\u306E\u70B9\u3082\u96A3\u306B\u540C\u3058\u9AD8\u3055\u4EE5\u4E0A\
      \u3092\u3082\u3064\u88DC\u5B8C\u5217\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OppositeMonotoneColoring.hpp
    title: "\u5217\u3092\u53B3\u5BC6\u5897\u52A0\u5217\u3068\u53B3\u5BC6\u6E1B\u5C11\
      \u5217\u3078\u9806\u5E8F\u3092\u4FDD\u3063\u3066\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OptimalRankedSubsequenceQueries.hpp
    title: "\u6700\u5927\u548C\u304B\u3064\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u90E8\
      \u5206\u5217\u306E\u6307\u5B9A\u8981\u7D20\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnequalNeighborRaiseCosts.hpp
    title: "\u96A3\u63A5\u3057\u305F\u9AD8\u3055\u3092\u5168\u3066\u7570\u306A\u3089\
      \u305B\u308B\u6700\u5C0F\u52A0\u7B97\u8CBB\u7528"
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
  bundledCode: "#line 2 \"daily/algorithm/CommonSumCoarsening.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonSumCoarsening.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonSumCoarsening.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CommonSumBlocks {\n  std::vector<int> ends_a, ends_b;\n  std::vector<std::int64_t>\
    \ values;\n};\ninline std::optional<CommonSumBlocks> common_sum_coarsening(const\
    \ std::vector<int> &a,\n                                                     \
    \       const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (b.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  auto pref = [](const std::vector<int> &v) {\n    std::vector<L> s(v.size()\
    \ + 1);\n    for (int i = 0; i < (int)v.size(); ++i) {\n      if (v[i] < 0) {\n\
    \        throw std::invalid_argument(\"negative item\");\n      }\n      s[i +\
    \ 1] = s[i] + v[i];\n    }\n    return s;\n  };\n  auto x = pref(a), y = pref(b);\n\
    \  if (a.empty() != b.empty() || x.back() != y.back()) {\n    return std::nullopt;\n\
    \  }\n  CommonSumBlocks z;\n  L prev = 0;\n  int i = 1, j = 1;\n  while (i < (int)a.size()\
    \ && j < (int)b.size()) {\n    if (x[i] < y[j]) {\n      ++i;\n    } else if (x[i]\
    \ > y[j]) {\n      ++j;\n    } else {\n      z.values.push_back(x[i] - prev);\n\
    \      prev = x[i];\n      z.ends_a.push_back(i++);\n      z.ends_b.push_back(j++);\n\
    \    }\n  }\n  if (!a.empty()) {\n    z.values.push_back(x.back() - prev);\n \
    \   z.ends_a.push_back((int)a.size());\n    z.ends_b.push_back((int)b.size());\n\
    \  }\n  return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongestRunRemovalTrace.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestRunRemovalTrace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestRunRemovalTrace.hpp.html\n\
    #line 7 \"daily/algorithm/LongestRunRemovalTrace.hpp\"\n#include <set>\n#line\
    \ 9 \"daily/algorithm/LongestRunRemovalTrace.hpp\"\n#include <utility>\n#line\
    \ 11 \"daily/algorithm/LongestRunRemovalTrace.hpp\"\n\nnamespace eez::daily {\n\
    struct LongestRunRemoval {\n  int first, value, count;\n};\ninline std::vector<LongestRunRemoval>\
    \ longest_run_removal_trace(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<LongestRunRemoval>\
    \ g;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!g.empty() && g.back().value\
    \ == a[i]) {\n      ++g.back().count;\n    } else {\n      g.push_back({i, a[i],\
    \ 1});\n    }\n  }\n  int n = (int)g.size();\n  std::vector<int> prev(n), next(n);\n\
    \  std::set<std::pair<int, int>> ord;\n  for (int i = 0; i < n; ++i) {\n    prev[i]\
    \ = i - 1;\n    next[i] = i + 1;\n    ord.emplace(-g[i].count, i);\n  }\n  std::vector<LongestRunRemoval>\
    \ out;\n  while (!ord.empty()) {\n    int i = ord.begin()->second;\n    ord.erase(ord.begin());\n\
    \    out.push_back(g[i]);\n    int l = prev[i], r = next[i];\n    if (l >= 0)\
    \ {\n      next[l] = r;\n    }\n    if (r < n) {\n      prev[r] = l;\n    }\n\
    \    if (l >= 0 && r < n && g[l].value == g[r].value) {\n      ord.erase({-g[l].count,\
    \ l});\n      ord.erase({-g[r].count, r});\n      g[l].count += g[r].count;\n\
    \      next[l] = next[r];\n      if (next[r] < n) {\n        prev[next[r]] = l;\n\
    \      }\n      ord.emplace(-g[l].count, l);\n    }\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/OppositeMonotoneColoring.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeMonotoneColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeMonotoneColoring.hpp.html\n\
    #line 5 \"daily/algorithm/OppositeMonotoneColoring.hpp\"\n#include <array>\n#line\
    \ 12 \"daily/algorithm/OppositeMonotoneColoring.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> opposite_monotone_coloring(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  if (a.empty()) {\n    return std::vector<int>{};\n  }\n \
    \ int n = (int)a.size();\n  std::optional<L> right = std::numeric_limits<L>::max(),\
    \ left = std::numeric_limits<L>::min();\n  std::vector<std::array<int, 2>> par(n);\n\
    \  for (int i = 1; i < n; ++i) {\n    std::optional<L> nr, nl;\n    if (right\
    \ && a[i - 1] < a[i]) {\n      nr = *right;\n      par[i][0] = 0;\n    }\n   \
    \ if (left && *left < a[i] && (!nr || a[i - 1] > *nr)) {\n      nr = a[i - 1];\n\
    \      par[i][0] = 1;\n    }\n    if (left && a[i - 1] > a[i]) {\n      nl = *left;\n\
    \      par[i][1] = 1;\n    }\n    if (right && *right > a[i] && (!nl || a[i -\
    \ 1] < *nl)) {\n      nl = a[i - 1];\n      par[i][1] = 0;\n    }\n    right =\
    \ nr;\n    left = nl;\n  }\n  if (!right && !left) {\n    return std::nullopt;\n\
    \  }\n  int state = right ? 0 : 1;\n  std::vector<int> colors(n);\n  for (int\
    \ i = n; i-- > 0;) {\n    colors[i] = state;\n    if (i) {\n      state = par[i][state];\n\
    \    }\n  }\n  return colors;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UnequalNeighborRaiseCosts.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRaiseCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRaiseCosts.hpp.html\n\
    #line 11 \"daily/algorithm/UnequalNeighborRaiseCosts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UnequalRaisePlan {\n  std::int64_t cost;\n  std::vector<int> add;\n\
    };\ninline UnequalRaisePlan unequal_neighbor_raise_costs(const std::vector<int>\
    \ &a,\n                                                     const std::vector<int>\
    \ &price) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != price.size()) {\n    throw std::invalid_argument(\"length mismatch\");\n\
    \  }\n  for (int x : price) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative raise price\");\n    }\n  }\n  using L = std::int64_t;\n  int n = (int)a.size();\n\
    \  if (!n) {\n    return {0, {}};\n  }\n  std::array<L, 3> d = {0, price[0], 2\
    \ * L(price[0])};\n  std::vector<std::array<int, 3>> from(n);\n  for (int i =\
    \ 1; i < n; ++i) {\n    std::array<L, 3> next{};\n    for (int x = 0; x < 3; ++x)\
    \ {\n      L best = std::numeric_limits<L>::max();\n      for (int y = 0; y <\
    \ 3; ++y) {\n        if (L(a[i]) + x != L(a[i - 1]) + y && d[y] < best) {\n  \
    \        best = d[y];\n          from[i][x] = y;\n        }\n      }\n      next[x]\
    \ = best + L(x) * price[i];\n    }\n    d = next;\n  }\n  int x = (int)(std::min_element(d.begin(),\
    \ d.end()) - d.begin());\n  L cost = d[x];\n  std::vector<int> additions(n);\n\
    \  for (int i = n; i-- > 0;) {\n    additions[i] = x;\n    if (i) {\n      x =\
    \ from[i][x];\n    }\n  }\n  return {cost, additions};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/NeighborSupportedPeakFillCount.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedPeakFillCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedPeakFillCount.hpp.html\n\
    #line 11 \"daily/algorithm/NeighborSupportedPeakFillCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int neighbor_supported_peak_fill_count(const std::vector<std::optional<int>>\
    \ &a, int v,\n                                              int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (v <= 0 || mod <= 0) {\n\
    \    throw std::invalid_argument(\"invalid alphabet or modulus\");\n  }\n  if\
    \ (v > 1000000) {\n    throw std::length_error(\"alphabet too large\");\n  }\n\
    \  for (auto x : a) {\n    if (x && (*x < 0 || *x >= v)) {\n      throw std::invalid_argument(\"\
    invalid fixed height\");\n    }\n  }\n  if (a.empty()) {\n    return 1 % mod;\n\
    \  }\n  using L = std::int64_t;\n  std::vector<int> need(v), good(v), n2(v), g2(v);\n\
    \  for (int x = 0; x < v; ++x) {\n    if (!a[0] || *a[0] == x) {\n      need[x]\
    \ = 1 % mod;\n    }\n  }\n  for (int i = 1; i < (int)a.size(); ++i) {\n    int\
    \ left = 0, right = 0;\n    for (int s : good) {\n      right = (int)((L(right)\
    \ + s) % mod);\n    }\n    for (int x = 0; x < v; ++x) {\n      right -= good[x];\n\
    \      if (right < 0) {\n        right += mod;\n      }\n      bool allow = !a[i]\
    \ || *a[i] == x;\n      n2[x] = allow ? left : 0;\n      g2[x] = allow ? (int)((L(right)\
    \ + good[x] + need[x]) % mod) : 0;\n      left = (int)((L(left) + need[x] + good[x])\
    \ % mod);\n    }\n    need.swap(n2);\n    good.swap(g2);\n  }\n  int result =\
    \ 0;\n  for (int x : good) {\n    result = (int)((L(result) + x) % mod);\n  }\n\
    \  return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LimitedWinterModeChanges.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedWinterModeChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedWinterModeChanges.hpp.html\n\
    #line 11 \"daily/algorithm/LimitedWinterModeChanges.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WinterModePlan {\n  int changes;\n  std::vector<bool> winter;\n};\n\
    inline std::optional<WinterModePlan> limited_winter_mode_changes(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative duration cap\");\n  }\n  int\
    \ n = (int)a.size(), last = -1, need = 0;\n  std::vector<bool> winter(n, false);\n\
    \  std::vector<std::pair<int, int>> gaps;\n  for (int i = 0; i < n; ++i) {\n \
    \   if (a[i] < 0) {\n      ++need;\n      winter[i] = true;\n      if (last >=\
    \ 0 && last + 1 < i) {\n        gaps.emplace_back(i - last - 1, last + 1);\n \
    \     }\n      last = i;\n    }\n  }\n  if (need > k) {\n    return std::nullopt;\n\
    \  }\n  if (!need) {\n    return WinterModePlan{0, winter};\n  }\n  int left =\
    \ k - need;\n  std::sort(gaps.begin(), gaps.end());\n  for (auto [len, start]\
    \ : gaps) {\n    if (len > left) {\n      break;\n    }\n    left -= len;\n  \
    \  std::fill(winter.begin() + start, winter.begin() + start + len, true);\n  }\n\
    \  if (n - last - 1 <= left) {\n    std::fill(winter.begin() + last + 1, winter.end(),\
    \ true);\n  }\n  bool old = false;\n  int cost = 0;\n  for (bool v : winter) {\n\
    \    cost += v != old;\n    old = v;\n  }\n  return WinterModePlan{cost, winter};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciArgumentRangeShifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciArgumentRangeShifts.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 13 \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\
    \n\nnamespace eez::daily {\nclass FibonacciArgumentRangeShifts {\n  using U =\
    \ std::uint64_t;\n  using L = std::int64_t;\n  using B = std::array<int, 2>;\n\
    \  using M = std::array<B, 2>;\n  static int dot(B x, B y, int m) { return (int)((L(x[0])\
    \ * y[0] + L(x[1]) * y[1]) % m); }\n  struct Merge {\n    int m;\n    B operator()(B\
    \ x, B y) const {\n      return {(int)((L(x[0]) + y[0]) % m), (int)((L(x[1]) +\
    \ y[1]) % m)};\n    }\n  };\n  struct Apply {\n    int m;\n    B operator()(const\
    \ M &f, B x) const { return {dot(f[0], x, m), dot(f[1], x, m)}; }\n  };\n  struct\
    \ Compose {\n    int m;\n    M operator()(const M &a, const M &b) const {\n  \
    \    M ans{};\n      for (int i = 0; i < 2; ++i) {\n        for (int j = 0; j\
    \ < 2; ++j) {\n          ans[i][j] = dot(a[i], {b[0][j], b[1][j]}, m);\n     \
    \   }\n      }\n      return ans;\n    }\n  };\n  using Tree = LazySegmentTree<B,\
    \ M, Merge, Apply, Compose>;\n  int mod_;\n  Tree tree_;\n  static M power(U d,\
    \ int mod) {\n    M ret = {B{1 % mod, 0}, B{0, 1 % mod}}, f = {B{0, 1 % mod},\
    \ B{1 % mod, 1 % mod}};\n    Compose mul{mod};\n    while (d) {\n      if (d &\
    \ 1) {\n        ret = mul(ret, f);\n      }\n      d >>= 1;\n      if (d) {\n\
    \        f = mul(f, f);\n      }\n    }\n    return ret;\n  }\n  static Tree build(const\
    \ std::vector<U> &a, int m) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (m <= 0) {\n      throw std::invalid_argument(\"nonpositive modulus\");\n  \
    \  }\n    std::vector<B> leaves;\n    leaves.reserve(a.size());\n    for (U e\
    \ : a) {\n      auto f = power(e, m);\n      leaves.push_back({f[0][1], f[1][1]});\n\
    \    }\n    return Tree(std::move(leaves), B{0, 0}, Merge{m}, Apply{m}, Compose{m});\n\
    \  }\n\npublic:\n  FibonacciArgumentRangeShifts(const std::vector<U> &a, int m)\
    \ : mod_(m), tree_(build(a, m)) {}\n  void shift(std::size_t l, std::size_t r,\
    \ U d) { tree_.apply(l, r, power(d, mod_)); }\n  int sum(std::size_t l, std::size_t\
    \ r) { return tree_.fold(l, r)[0]; }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/OptimalRankedSubsequenceQueries.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalRankedSubsequenceQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalRankedSubsequenceQueries.hpp.html\n\
    #line 7 \"daily/algorithm/OptimalRankedSubsequenceQueries.hpp\"\n#include <numeric>\n\
    #line 9 \"daily/algorithm/OptimalRankedSubsequenceQueries.hpp\"\n#include <tuple>\n\
    #line 12 \"daily/algorithm/OptimalRankedSubsequenceQueries.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::pair<int, int>>\noptimal_ranked_subsequence_queries(const\
    \ std::vector<int> &a,\n                                   const std::vector<std::pair<int,\
    \ int>> &qs) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (qs.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many queries\");\n  }\n  int n = (int)a.size();\n  std::vector<int>\
    \ ix(n);\n  std::iota(ix.begin(), ix.end(), 0);\n  std::sort(ix.begin(), ix.end(),\
    \ [&](int i, int j) { return a[i] != a[j] ? a[i] > a[j] : i < j; });\n  std::vector<std::tuple<int,\
    \ int, int>> queries;\n  for (int i = 0; i < (int)qs.size(); ++i) {\n    auto\
    \ [k, p] = qs[i];\n    if (k < 1 || k > n || p < 0 || p >= k) {\n      throw std::invalid_argument(\"\
    invalid rank query\");\n    }\n    queries.emplace_back(k, p, i);\n  }\n  std::sort(queries.begin(),\
    \ queries.end());\n  std::vector<int> fen(n + 1);\n  std::vector<std::pair<int,\
    \ int>> out(qs.size());\n  int have = 0, step = 1;\n  while (step <= n / 2) {\n\
    \    step *= 2;\n  }\n  for (auto [k, rank, id] : queries) {\n    while (have\
    \ < k) {\n      int pos = ix[have++];\n      for (int i = pos + 1; i <= n; i +=\
    \ i & -i) {\n        ++fen[i];\n      }\n    }\n    int point = 0;\n    for (int\
    \ d = step; d; d /= 2) {\n      if (point + d <= n && fen[point + d] <= rank)\
    \ {\n        rank -= fen[point + d];\n        point += d;\n      }\n    }\n  \
    \  out[id] = {point, a[point]};\n  }\n  return out;\n}\n} // namespace eez::daily\n\
    #line 10 \"tests/sequence_transforms/range2_18.cpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <iostream>\n#line 14 \"tests/sequence_transforms/range2_18.cpp\"\
    \n#include <random>\n#line 16 \"tests/sequence_transforms/range2_18.cpp\"\nusing\
    \ namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using U = std::uint64_t;\nusing E = std::pair<int, int>;\nstatic std::set<V> coarse(const\
    \ V &a) {\n  if (a.empty()) {\n    return {V{}};\n  }\n  int n = (int)a.size();\n\
    \  std::set<V> s;\n  for (int m = 0; m < (1 << (n - 1)); ++m) {\n    V out;\n\
    \    int sum = 0;\n    for (int i = 0; i < n; ++i) {\n      sum += a[i];\n   \
    \   if (i + 1 == n || (m >> i & 1)) {\n        out.push_back(sum);\n        sum\
    \ = 0;\n      }\n    }\n    s.insert(out);\n  }\n  return s;\n}\nstatic bool coloring(const\
    \ V &a, const V &c) {\n  L up = LLONG_MIN, down = LLONG_MAX;\n  for (int i = 0;\
    \ i < (int)a.size(); ++i) {\n    if (!c[i]) {\n      if (up >= a[i]) {\n     \
    \   return false;\n      }\n      up = a[i];\n    } else {\n      if (down <=\
    \ a[i]) {\n        return false;\n      }\n      down = a[i];\n    }\n  }\n  return\
    \ true;\n}\nstatic int peak(const std::vector<std::optional<int>> &a, int v) {\n\
    \  V w;\n  int count = 0;\n  auto f = [&](auto &&self) -> void {\n    if (w.size()\
    \ == a.size()) {\n      for (int i = 0; i < (int)w.size(); ++i) {\n        if\
    \ (!(i > 0 && w[i - 1] >= w[i]) && !(i + 1 < (int)w.size() && w[i + 1] >= w[i]))\
    \ {\n          return;\n        }\n      }\n      ++count;\n      return;\n  \
    \  }\n    for (int x = 0; x < v; ++x) {\n      if (!a[w.size()] || *a[w.size()]\
    \ == x) {\n        w.push_back(x);\n        self(self);\n        w.pop_back();\n\
    \      }\n    }\n  };\n  f(f);\n  return count;\n}\nstatic L raises(const V &a,\
    \ const V &price) {\n  if (a.empty()) {\n    return 0;\n  }\n  L best = LLONG_MAX;\n\
    \  auto f = [&](auto &&self, int i, L prev, L cost) -> void {\n    if (cost >=\
    \ best) {\n      return;\n    }\n    if (i == (int)a.size()) {\n      best = cost;\n\
    \      return;\n    }\n    for (int t = 0; t <= 4; ++t) {\n      L h = L(a[i])\
    \ + t;\n      if (prev != h) {\n        self(self, i + 1, h, cost + L(t) * price[i]);\n\
    \      }\n    }\n  };\n  f(f, 0, LLONG_MIN, 0);\n  return best;\n}\nstatic int\
    \ fib(int t, int mod) {\n  int f = 0, g = 1 % mod;\n  for (int i = 0; i < t; ++i)\
    \ {\n    int h = (int)((L(f) + g) % mod);\n    f = g;\n    g = h;\n  }\n  return\
    \ f;\n}\nint main() {\n  std::mt19937 gen(180921);\n  int cnt = 0;\n  for (int\
    \ it = 0; it < 420; ++it) {\n    int n = gen() % 9, m = gen() % 8;\n    V a(n),\
    \ b(m);\n    for (int &x : a) {\n      x = gen() % 4;\n    }\n    for (int &x\
    \ : b) {\n      x = gen() % 4;\n    }\n    auto ca = coarse(a), cb = coarse(b);\n\
    \    int size = -1;\n    for (const auto &x : ca) {\n      if (cb.count(x)) {\n\
    \        size = std::max(size, (int)x.size());\n      }\n    }\n    auto cm =\
    \ common_sum_coarsening(a, b);\n    assert(bool(cm) == (size >= 0));\n    if (cm)\
    \ {\n      assert((int)cm->values.size() == size && ca.count(V(cm->values.begin(),\
    \ cm->values.end())) &&\n             cb.count(V(cm->values.begin(), cm->values.end())));\n\
    \      auto replay = [&](const V &v, const V &ends) {\n        int l = 0, i =\
    \ 0;\n        for (int r : ends) {\n          assert(l < r && r <= (int)v.size()\
    \ &&\n                 std::accumulate(v.begin() + l, v.begin() + r, L(0)) ==\
    \ cm->values[i++]);\n          l = r;\n        }\n        assert(l == (int)v.size());\n\
    \      };\n      replay(a, cm->ends_a);\n      replay(b, cm->ends_b);\n    }\n\
    \    ++cnt;\n    auto tr = longest_run_removal_trace(a);\n    std::vector<E> live;\n\
    \    for (int j = 0; j < n; ++j) {\n      live.emplace_back(a[j], j);\n    }\n\
    \    for (auto op : tr) {\n      int l = 0, sz = 0;\n      for (int i = 0; i <\
    \ (int)live.size();) {\n        int j = i + 1;\n        while (j < (int)live.size()\
    \ && live[j].first == live[i].first) {\n          ++j;\n        }\n        if\
    \ (j - i > sz) {\n          sz = j - i;\n          l = i;\n        }\n       \
    \ i = j;\n      }\n      assert(sz == op.count && op.first == live[l].second &&\
    \ op.value == live[l].first);\n      live.erase(live.begin() + l, live.begin()\
    \ + l + sz);\n    }\n    assert(live.empty());\n    ++cnt;\n    bool colorable\
    \ = false;\n    for (int mask = 0; mask < (1 << n); ++mask) {\n      V c(n);\n\
    \      for (int i = 0; i < n; ++i) {\n        c[i] = mask >> i & 1;\n      }\n\
    \      colorable |= coloring(a, c);\n    }\n    auto c = opposite_monotone_coloring(a);\n\
    \    assert(bool(c) == colorable);\n    if (c) {\n      assert(coloring(a, *c));\n\
    \    }\n    ++cnt;\n    V prices(n);\n    for (int &x : prices) {\n      x = gen()\
    \ % 8;\n    }\n    auto p = unequal_neighbor_raise_costs(a, prices);\n    L val\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n      assert(p.add[i] >= 0 && p.add[i]\
    \ <= 2);\n      if (i) {\n        assert(a[i] + p.add[i] != a[i - 1] + p.add[i\
    \ - 1]);\n      }\n      val += L(prices[i]) * p.add[i];\n    }\n    assert(val\
    \ == p.cost && val == raises(a, prices));\n    ++cnt;\n    int v = gen() % 4 +\
    \ 1, mod = 1 + gen() % 9;\n    std::vector<std::optional<int>> na(n);\n    for\
    \ (auto &x : na) {\n      if (gen() % 2) {\n        x = gen() % v;\n      }\n\
    \    }\n    assert(neighbor_supported_peak_fill_count(na, v, mod) == peak(na,\
    \ v) % mod);\n    ++cnt;\n    V temp(n);\n    for (auto &x : temp) {\n      x\
    \ = int(gen() % 5) - 2;\n    }\n    for (int k = 0; k <= n; ++k) {\n      int\
    \ mincost = INT_MAX;\n      for (int mask = 0; mask < (1 << n); ++mask) {\n  \
    \      if (std::popcount((unsigned)mask) <= k) {\n          bool ok = true, old\
    \ = false;\n          int cost = 0;\n          for (int j = 0; j < n; ++j) {\n\
    \            bool snowy = mask >> j & 1;\n            ok &= snowy || temp[j] >=\
    \ 0;\n            cost += snowy != old;\n            old = snowy;\n          }\n\
    \          if (ok) {\n            mincost = std::min(mincost, cost);\n       \
    \   }\n        }\n      }\n      auto ti = limited_winter_mode_changes(temp, k);\n\
    \      assert(bool(ti) == (mincost != INT_MAX));\n      if (ti) {\n        int\
    \ cost = 0, used = 0;\n        bool prev = false;\n        for (int j = 0; j <\
    \ n; ++j) {\n          bool s = ti->winter[j];\n          assert(s || temp[j]\
    \ >= 0);\n          cost += s != prev;\n          used += s;\n          prev =\
    \ s;\n        }\n        assert(cost == mincost && ti->changes == cost && used\
    \ <= k);\n      }\n      ++cnt;\n    }\n    int mm = (it % 6 == 0 ? INT_MAX :\
    \ mod);\n    std::vector<U> ex(a.begin(), a.end());\n    FibonacciArgumentRangeShifts\
    \ ff(ex, mm);\n    V literal = a;\n    for (int t = 0; t < 9; ++t) {\n      int\
    \ l = gen() % (n + 1), r = gen() % (n + 1), d = gen() % 7;\n      if (l > r) {\n\
    \        std::swap(l, r);\n      }\n      ff.shift(l, r, d);\n      for (int j\
    \ = l; j < r; ++j) {\n        literal[j] += d;\n      }\n      for (int i = 0;\
    \ i <= n; ++i) {\n        int k = i + gen() % (n - i + 1), s = 0;\n        for\
    \ (int j = i; j < k; ++j) {\n          s = (int)((L(s) + fib(literal[j], mm))\
    \ % mm);\n        }\n        assert(ff.sum(i, k) == s);\n        ++cnt;\n    \
    \  }\n    }\n    std::vector<E> qs;\n    for (int k = 1; k <= n; ++k) {\n    \
    \  for (int pos = 0; pos < k; ++pos) {\n        qs.emplace_back(k, pos);\n   \
    \   }\n    }\n    std::shuffle(qs.begin(), qs.end(), gen);\n    auto out = optimal_ranked_subsequence_queries(a,\
    \ qs);\n    for (int q = 0; q < (int)qs.size(); ++q) {\n      auto [k, pos] =\
    \ qs[q];\n      L best = LLONG_MIN;\n      V bestseq, idx;\n      for (int mask\
    \ = 0; mask < (1 << n); ++mask) {\n        if (std::popcount((unsigned)mask) ==\
    \ k) {\n          V seq, which;\n          L sum = 0;\n          for (int i =\
    \ 0; i < n; ++i) {\n            if (mask >> i & 1) {\n              which.push_back(i);\n\
    \              seq.push_back(a[i]);\n              sum += a[i];\n            }\n\
    \          }\n          if (sum > best || (sum == best && std::pair(seq, which)\
    \ < std::pair(bestseq, idx))) {\n            best = sum;\n            bestseq\
    \ = std::move(seq);\n            idx = std::move(which);\n          }\n      \
    \  }\n      }\n      assert(out[q] == E(idx[pos], bestseq[pos]));\n      ++cnt;\n\
    \    }\n  }\n  assert(common_sum_coarsening({11, 2, 3, 5, 7}, {11, 7, 3, 7})->values.size()\
    \ == 3);\n  assert(!common_sum_coarsening({1, 2}, {100}));\n  assert(common_sum_coarsening({1,\
    \ 2, 3}, {1, 2, 3})->values.size() == 3);\n  cnt += 3;\n  assert(longest_run_removal_trace({2,\
    \ 5, 5, 2}).size() == 2);\n  assert(longest_run_removal_trace({6, 3, 4, 1, 5}).size()\
    \ == 5);\n  assert(longest_run_removal_trace({4, 4, 4, 2, 2, 100, 100, 100}).size()\
    \ == 3);\n  assert(longest_run_removal_trace({10, 10, 50, 10, 50, 50}).size()\
    \ == 4);\n  cnt += 4;\n  assert(opposite_monotone_coloring({5, 1, 3, 6, 8, 2,\
    \ 9, 0, 10}));\n  assert(!opposite_monotone_coloring({1, 2, 4, 0, 2}));\n  cnt\
    \ += 2;\n  assert(neighbor_supported_peak_fill_count({0, std::nullopt, 1}, 200,\
    \ 998244353) == 1);\n  assert(neighbor_supported_peak_fill_count({std::nullopt,\
    \ std::nullopt}, 200, 998244353) == 200);\n  cnt += 2;\n  assert(limited_winter_mode_changes({-5,\
    \ 20, -3, 0}, 3)->changes == 2);\n  assert(limited_winter_mode_changes({-5, 20,\
    \ -3, 0}, 2)->changes == 4);\n  assert(limited_winter_mode_changes({2, -5, 1,\
    \ 3, 0, 0, -4, -3, 1, 0}, 6)->changes == 3);\n  cnt += 3;\n  FibonacciArgumentRangeShifts\
    \ official({1, 1, 2, 1, 1}, 1000000007);\n  assert(official.sum(0, 5) == 5);\n\
    \  official.shift(1, 4, 2);\n  assert(official.sum(1, 4) == 7 && official.sum(0,\
    \ 5) == 9);\n  ++cnt;\n  FibonacciArgumentRangeShifts huge({UINT64_MAX - 1}, 2);\n\
    \  assert(huge.sum(0, 1) == 1);\n  huge.shift(0, 1, 2);\n  assert(huge.sum(0,\
    \ 1) == 1);\n  huge.shift(0, 1, UINT64_MAX - 1);\n  assert(huge.sum(0, 1) == 0);\n\
    \  ++cnt;\n  std::cout << cnt << \" range edit 18 oracle comparisons passed\\\
    n\";\n}\n"
  code: "#include \"daily/algorithm/CommonSumCoarsening.hpp\"\n#include \"daily/algorithm/LongestRunRemovalTrace.hpp\"\
    \n#include \"daily/algorithm/OppositeMonotoneColoring.hpp\"\n#include \"daily/algorithm/UnequalNeighborRaiseCosts.hpp\"\
    \n#include \"daily/algorithm/NeighborSupportedPeakFillCount.hpp\"\n#include \"\
    daily/algorithm/LimitedWinterModeChanges.hpp\"\n#include \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\
    \n#include \"daily/algorithm/OptimalRankedSubsequenceQueries.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <climits>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing V = std::vector<int>;\n\
    using L = std::int64_t;\nusing U = std::uint64_t;\nusing E = std::pair<int, int>;\n\
    static std::set<V> coarse(const V &a) {\n  if (a.empty()) {\n    return {V{}};\n\
    \  }\n  int n = (int)a.size();\n  std::set<V> s;\n  for (int m = 0; m < (1 <<\
    \ (n - 1)); ++m) {\n    V out;\n    int sum = 0;\n    for (int i = 0; i < n; ++i)\
    \ {\n      sum += a[i];\n      if (i + 1 == n || (m >> i & 1)) {\n        out.push_back(sum);\n\
    \        sum = 0;\n      }\n    }\n    s.insert(out);\n  }\n  return s;\n}\nstatic\
    \ bool coloring(const V &a, const V &c) {\n  L up = LLONG_MIN, down = LLONG_MAX;\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!c[i]) {\n      if (up >=\
    \ a[i]) {\n        return false;\n      }\n      up = a[i];\n    } else {\n  \
    \    if (down <= a[i]) {\n        return false;\n      }\n      down = a[i];\n\
    \    }\n  }\n  return true;\n}\nstatic int peak(const std::vector<std::optional<int>>\
    \ &a, int v) {\n  V w;\n  int count = 0;\n  auto f = [&](auto &&self) -> void\
    \ {\n    if (w.size() == a.size()) {\n      for (int i = 0; i < (int)w.size();\
    \ ++i) {\n        if (!(i > 0 && w[i - 1] >= w[i]) && !(i + 1 < (int)w.size()\
    \ && w[i + 1] >= w[i])) {\n          return;\n        }\n      }\n      ++count;\n\
    \      return;\n    }\n    for (int x = 0; x < v; ++x) {\n      if (!a[w.size()]\
    \ || *a[w.size()] == x) {\n        w.push_back(x);\n        self(self);\n    \
    \    w.pop_back();\n      }\n    }\n  };\n  f(f);\n  return count;\n}\nstatic\
    \ L raises(const V &a, const V &price) {\n  if (a.empty()) {\n    return 0;\n\
    \  }\n  L best = LLONG_MAX;\n  auto f = [&](auto &&self, int i, L prev, L cost)\
    \ -> void {\n    if (cost >= best) {\n      return;\n    }\n    if (i == (int)a.size())\
    \ {\n      best = cost;\n      return;\n    }\n    for (int t = 0; t <= 4; ++t)\
    \ {\n      L h = L(a[i]) + t;\n      if (prev != h) {\n        self(self, i +\
    \ 1, h, cost + L(t) * price[i]);\n      }\n    }\n  };\n  f(f, 0, LLONG_MIN, 0);\n\
    \  return best;\n}\nstatic int fib(int t, int mod) {\n  int f = 0, g = 1 % mod;\n\
    \  for (int i = 0; i < t; ++i) {\n    int h = (int)((L(f) + g) % mod);\n    f\
    \ = g;\n    g = h;\n  }\n  return f;\n}\nint main() {\n  std::mt19937 gen(180921);\n\
    \  int cnt = 0;\n  for (int it = 0; it < 420; ++it) {\n    int n = gen() % 9,\
    \ m = gen() % 8;\n    V a(n), b(m);\n    for (int &x : a) {\n      x = gen() %\
    \ 4;\n    }\n    for (int &x : b) {\n      x = gen() % 4;\n    }\n    auto ca\
    \ = coarse(a), cb = coarse(b);\n    int size = -1;\n    for (const auto &x : ca)\
    \ {\n      if (cb.count(x)) {\n        size = std::max(size, (int)x.size());\n\
    \      }\n    }\n    auto cm = common_sum_coarsening(a, b);\n    assert(bool(cm)\
    \ == (size >= 0));\n    if (cm) {\n      assert((int)cm->values.size() == size\
    \ && ca.count(V(cm->values.begin(), cm->values.end())) &&\n             cb.count(V(cm->values.begin(),\
    \ cm->values.end())));\n      auto replay = [&](const V &v, const V &ends) {\n\
    \        int l = 0, i = 0;\n        for (int r : ends) {\n          assert(l <\
    \ r && r <= (int)v.size() &&\n                 std::accumulate(v.begin() + l,\
    \ v.begin() + r, L(0)) == cm->values[i++]);\n          l = r;\n        }\n   \
    \     assert(l == (int)v.size());\n      };\n      replay(a, cm->ends_a);\n  \
    \    replay(b, cm->ends_b);\n    }\n    ++cnt;\n    auto tr = longest_run_removal_trace(a);\n\
    \    std::vector<E> live;\n    for (int j = 0; j < n; ++j) {\n      live.emplace_back(a[j],\
    \ j);\n    }\n    for (auto op : tr) {\n      int l = 0, sz = 0;\n      for (int\
    \ i = 0; i < (int)live.size();) {\n        int j = i + 1;\n        while (j <\
    \ (int)live.size() && live[j].first == live[i].first) {\n          ++j;\n    \
    \    }\n        if (j - i > sz) {\n          sz = j - i;\n          l = i;\n \
    \       }\n        i = j;\n      }\n      assert(sz == op.count && op.first ==\
    \ live[l].second && op.value == live[l].first);\n      live.erase(live.begin()\
    \ + l, live.begin() + l + sz);\n    }\n    assert(live.empty());\n    ++cnt;\n\
    \    bool colorable = false;\n    for (int mask = 0; mask < (1 << n); ++mask)\
    \ {\n      V c(n);\n      for (int i = 0; i < n; ++i) {\n        c[i] = mask >>\
    \ i & 1;\n      }\n      colorable |= coloring(a, c);\n    }\n    auto c = opposite_monotone_coloring(a);\n\
    \    assert(bool(c) == colorable);\n    if (c) {\n      assert(coloring(a, *c));\n\
    \    }\n    ++cnt;\n    V prices(n);\n    for (int &x : prices) {\n      x = gen()\
    \ % 8;\n    }\n    auto p = unequal_neighbor_raise_costs(a, prices);\n    L val\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n      assert(p.add[i] >= 0 && p.add[i]\
    \ <= 2);\n      if (i) {\n        assert(a[i] + p.add[i] != a[i - 1] + p.add[i\
    \ - 1]);\n      }\n      val += L(prices[i]) * p.add[i];\n    }\n    assert(val\
    \ == p.cost && val == raises(a, prices));\n    ++cnt;\n    int v = gen() % 4 +\
    \ 1, mod = 1 + gen() % 9;\n    std::vector<std::optional<int>> na(n);\n    for\
    \ (auto &x : na) {\n      if (gen() % 2) {\n        x = gen() % v;\n      }\n\
    \    }\n    assert(neighbor_supported_peak_fill_count(na, v, mod) == peak(na,\
    \ v) % mod);\n    ++cnt;\n    V temp(n);\n    for (auto &x : temp) {\n      x\
    \ = int(gen() % 5) - 2;\n    }\n    for (int k = 0; k <= n; ++k) {\n      int\
    \ mincost = INT_MAX;\n      for (int mask = 0; mask < (1 << n); ++mask) {\n  \
    \      if (std::popcount((unsigned)mask) <= k) {\n          bool ok = true, old\
    \ = false;\n          int cost = 0;\n          for (int j = 0; j < n; ++j) {\n\
    \            bool snowy = mask >> j & 1;\n            ok &= snowy || temp[j] >=\
    \ 0;\n            cost += snowy != old;\n            old = snowy;\n          }\n\
    \          if (ok) {\n            mincost = std::min(mincost, cost);\n       \
    \   }\n        }\n      }\n      auto ti = limited_winter_mode_changes(temp, k);\n\
    \      assert(bool(ti) == (mincost != INT_MAX));\n      if (ti) {\n        int\
    \ cost = 0, used = 0;\n        bool prev = false;\n        for (int j = 0; j <\
    \ n; ++j) {\n          bool s = ti->winter[j];\n          assert(s || temp[j]\
    \ >= 0);\n          cost += s != prev;\n          used += s;\n          prev =\
    \ s;\n        }\n        assert(cost == mincost && ti->changes == cost && used\
    \ <= k);\n      }\n      ++cnt;\n    }\n    int mm = (it % 6 == 0 ? INT_MAX :\
    \ mod);\n    std::vector<U> ex(a.begin(), a.end());\n    FibonacciArgumentRangeShifts\
    \ ff(ex, mm);\n    V literal = a;\n    for (int t = 0; t < 9; ++t) {\n      int\
    \ l = gen() % (n + 1), r = gen() % (n + 1), d = gen() % 7;\n      if (l > r) {\n\
    \        std::swap(l, r);\n      }\n      ff.shift(l, r, d);\n      for (int j\
    \ = l; j < r; ++j) {\n        literal[j] += d;\n      }\n      for (int i = 0;\
    \ i <= n; ++i) {\n        int k = i + gen() % (n - i + 1), s = 0;\n        for\
    \ (int j = i; j < k; ++j) {\n          s = (int)((L(s) + fib(literal[j], mm))\
    \ % mm);\n        }\n        assert(ff.sum(i, k) == s);\n        ++cnt;\n    \
    \  }\n    }\n    std::vector<E> qs;\n    for (int k = 1; k <= n; ++k) {\n    \
    \  for (int pos = 0; pos < k; ++pos) {\n        qs.emplace_back(k, pos);\n   \
    \   }\n    }\n    std::shuffle(qs.begin(), qs.end(), gen);\n    auto out = optimal_ranked_subsequence_queries(a,\
    \ qs);\n    for (int q = 0; q < (int)qs.size(); ++q) {\n      auto [k, pos] =\
    \ qs[q];\n      L best = LLONG_MIN;\n      V bestseq, idx;\n      for (int mask\
    \ = 0; mask < (1 << n); ++mask) {\n        if (std::popcount((unsigned)mask) ==\
    \ k) {\n          V seq, which;\n          L sum = 0;\n          for (int i =\
    \ 0; i < n; ++i) {\n            if (mask >> i & 1) {\n              which.push_back(i);\n\
    \              seq.push_back(a[i]);\n              sum += a[i];\n            }\n\
    \          }\n          if (sum > best || (sum == best && std::pair(seq, which)\
    \ < std::pair(bestseq, idx))) {\n            best = sum;\n            bestseq\
    \ = std::move(seq);\n            idx = std::move(which);\n          }\n      \
    \  }\n      }\n      assert(out[q] == E(idx[pos], bestseq[pos]));\n      ++cnt;\n\
    \    }\n  }\n  assert(common_sum_coarsening({11, 2, 3, 5, 7}, {11, 7, 3, 7})->values.size()\
    \ == 3);\n  assert(!common_sum_coarsening({1, 2}, {100}));\n  assert(common_sum_coarsening({1,\
    \ 2, 3}, {1, 2, 3})->values.size() == 3);\n  cnt += 3;\n  assert(longest_run_removal_trace({2,\
    \ 5, 5, 2}).size() == 2);\n  assert(longest_run_removal_trace({6, 3, 4, 1, 5}).size()\
    \ == 5);\n  assert(longest_run_removal_trace({4, 4, 4, 2, 2, 100, 100, 100}).size()\
    \ == 3);\n  assert(longest_run_removal_trace({10, 10, 50, 10, 50, 50}).size()\
    \ == 4);\n  cnt += 4;\n  assert(opposite_monotone_coloring({5, 1, 3, 6, 8, 2,\
    \ 9, 0, 10}));\n  assert(!opposite_monotone_coloring({1, 2, 4, 0, 2}));\n  cnt\
    \ += 2;\n  assert(neighbor_supported_peak_fill_count({0, std::nullopt, 1}, 200,\
    \ 998244353) == 1);\n  assert(neighbor_supported_peak_fill_count({std::nullopt,\
    \ std::nullopt}, 200, 998244353) == 200);\n  cnt += 2;\n  assert(limited_winter_mode_changes({-5,\
    \ 20, -3, 0}, 3)->changes == 2);\n  assert(limited_winter_mode_changes({-5, 20,\
    \ -3, 0}, 2)->changes == 4);\n  assert(limited_winter_mode_changes({2, -5, 1,\
    \ 3, 0, 0, -4, -3, 1, 0}, 6)->changes == 3);\n  cnt += 3;\n  FibonacciArgumentRangeShifts\
    \ official({1, 1, 2, 1, 1}, 1000000007);\n  assert(official.sum(0, 5) == 5);\n\
    \  official.shift(1, 4, 2);\n  assert(official.sum(1, 4) == 7 && official.sum(0,\
    \ 5) == 9);\n  ++cnt;\n  FibonacciArgumentRangeShifts huge({UINT64_MAX - 1}, 2);\n\
    \  assert(huge.sum(0, 1) == 1);\n  huge.shift(0, 1, 2);\n  assert(huge.sum(0,\
    \ 1) == 1);\n  huge.shift(0, 1, UINT64_MAX - 1);\n  assert(huge.sum(0, 1) == 0);\n\
    \  ++cnt;\n  std::cout << cnt << \" range edit 18 oracle comparisons passed\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/CommonSumCoarsening.hpp
  - daily/algorithm/LongestRunRemovalTrace.hpp
  - daily/algorithm/OppositeMonotoneColoring.hpp
  - daily/algorithm/UnequalNeighborRaiseCosts.hpp
  - daily/algorithm/NeighborSupportedPeakFillCount.hpp
  - daily/algorithm/LimitedWinterModeChanges.hpp
  - daily/algorithm/FibonacciArgumentRangeShifts.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/OptimalRankedSubsequenceQueries.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_18.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_18.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_18.cpp
- /library/tests/sequence_transforms/range2_18.cpp.html
title: tests/sequence_transforms/range2_18.cpp
---
