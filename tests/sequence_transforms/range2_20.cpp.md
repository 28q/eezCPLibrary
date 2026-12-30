---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveWindowRepairIndex.hpp
    title: "\u56FA\u5B9A\u9577\u306E\u9023\u7D9A\u5897\u52A0\u5217\u3092\u4F5C\u308B\
      \u6700\u5C11\u4FEE\u6B63\u8CBB\u3092\u63A5\u982D\u8F9E\u5225\u306B\u96C6\u8A08\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactOnceRandomSegmentCover.hpp
    title: "\u72EC\u7ACB\u306B\u6709\u52B9\u5316\u3059\u308B\u533A\u9593\u3067\u5404\
      \u70B9\u3092\u4E00\u5EA6\u3060\u3051\u8986\u3046\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/MexOverwriteMaximumSumPlan.hpp
    title: "\u533A\u9593MEX\u306B\u3088\u308B\u4E00\u62EC\u4EE3\u5165\u3067\u5230\u9054\
      \u3059\u308B\u6700\u5927\u7DCF\u548C\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDoublingExponents.hpp
    title: "\u70B9\u500D\u5897\u3067\u975E\u6E1B\u5C11\u5217\u306B\u3059\u308B\u6700\
      \u5C11\u6307\u6570\u5217\u3092\u51FA\u529B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PointBonusSubarraySpectrum.hpp
    title: "\u6307\u5B9A\u500B\u6570\u306E\u70B9\u306B\u52A0\u7B97\u3057\u305F\u5F8C\
      \u306E\u6700\u5927\u533A\u9593\u548C\u3092\u500B\u6570\u5225\u306B\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleMultiplierSubarrayPlan.hpp
    title: "\u4E00\u533A\u9593\u3060\u3051\u5B9A\u6570\u4E57\u7B97\u3057\u305F\u5F8C\
      \u306E\u6700\u5927\u90E8\u5206\u5217\u548C\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoPaintOrderOmissions.hpp
    title: "\u6307\u5B9A\u533A\u9593\u3092\u3061\u3087\u3046\u30692\u500B\u524A\u9664\
      \u3057\u305F\u3068\u304D\u306E\u6700\u5927\u88AB\u8986\u70B9\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ExactOnceRandomSegmentCover.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactOnceRandomSegmentCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactOnceRandomSegmentCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RandomPaintSegment {\n  int l, r, p, q;\n};\ninline int exact_once_random_segment_cover(int\
    \ n, const std::vector<RandomPaintSegment> &segments) {\n  using I = std::int64_t;\n\
    \  constexpr int mod = 998244353;\n  if (n < 0) {\n    throw std::invalid_argument(\"\
    negative domain\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2 ||\n \
    \     segments.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"input too large\");\n  }\n  auto inverse\
    \ = [](I a) {\n    I b = 1;\n    int e = mod - 2;\n    while (e) {\n      if (e\
    \ & 1) {\n        b = b * a % mod;\n      }\n      a = a * a % mod;\n      e /=\
    \ 2;\n    }\n    return b;\n  };\n  std::vector<int> diff(n + 1), occupied(n +\
    \ 1);\n  for (auto [l, r, p, q] : segments) {\n    if (l < 0 || r > n || r <=\
    \ l || p < 0 || p > q || q <= 0 || q >= mod) {\n      throw std::invalid_argument(\"\
    invalid interval probability\");\n    }\n    if (p == q) {\n      ++diff[l];\n\
    \      --diff[r];\n    }\n  }\n  int active = 0;\n  for (int i = 0; i < n; ++i)\
    \ {\n    active += diff[i];\n    if (active > 1) {\n      return 0;\n    }\n \
    \   occupied[i + 1] = occupied[i] + active;\n  }\n  std::vector<std::vector<std::pair<int,\
    \ int>>> edges(n + 1);\n  I base = 1;\n  for (auto [l, r, p, q] : segments) {\n\
    \    if (p == q) {\n      edges[l].emplace_back(r, 1);\n      continue;\n    }\n\
    \    base = base * (q - p) % mod * inverse(q) % mod;\n    if (p > 0 && occupied[l]\
    \ == occupied[r]) {\n      edges[l].emplace_back(r, static_cast<int>(p * inverse(q\
    \ - p) % mod));\n    }\n  }\n  std::vector<I> dp(n + 1);\n  dp[0] = 1;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (auto [r, w] : edges[i]) {\n      dp[r] =\
    \ (dp[r] + dp[i] * w) % mod;\n    }\n  }\n  return static_cast<int>(base * dp[n]\
    \ % mod);\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ConsecutiveWindowRepairIndex.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveWindowRepairIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveWindowRepairIndex.hpp.html\n\
    #line 8 \"daily/algorithm/ConsecutiveWindowRepairIndex.hpp\"\n#include <map>\n\
    #include <set>\n#line 13 \"daily/algorithm/ConsecutiveWindowRepairIndex.hpp\"\n\
    \nnamespace eez::daily {\nclass ConsecutiveWindowRepairIndex {\n  using I = std::int64_t;\n\
    \  using P = std::pair<int, int>;\n  int n_, k_, w_;\n  std::vector<int> cost_;\n\
    \  std::vector<I> tail_;\n  std::vector<P> rmq_;\n  P min_at(int l, int r) const\
    \ {\n    P best{std::numeric_limits<int>::max(), 0};\n    for (l += w_, r += w_;\
    \ l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        best = std::min(best,\
    \ rmq_[l++]);\n      }\n      if (r & 1) {\n        best = std::min(best, rmq_[--r]);\n\
    \      }\n    }\n    return best;\n  }\n\npublic:\n  ConsecutiveWindowRepairIndex(const\
    \ std::vector<int> &a, int k) : k_(k) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    if (k <= 0 || k > n_) {\n      throw std::invalid_argument(\"\
    invalid window length\");\n    }\n    w_ = n_ - k + 1;\n    std::map<I, int> freq;\n\
    \    std::multiset<int> counts;\n    auto edit = [&](int i, int d) {\n      I\
    \ key = static_cast<I>(a[i]) - i;\n      int &f = freq[key];\n      if (f) {\n\
    \        counts.erase(counts.find(f));\n      }\n      f += d;\n      if (f) {\n\
    \        counts.insert(f);\n      } else {\n        freq.erase(key);\n      }\n\
    \    };\n    for (int i = 0; i < n_; ++i) {\n      edit(i, 1);\n      if (i >=\
    \ k) {\n        edit(i - k, -1);\n      }\n      if (i + 1 >= k) {\n        cost_.push_back(k\
    \ - *counts.rbegin());\n      }\n    }\n    rmq_.resize(2 * w_);\n    tail_.resize(w_\
    \ + 1);\n    std::vector<int> st;\n    for (int i = w_ - 1; i >= 0; --i) {\n \
    \     while (!st.empty() && cost_[st.back()] >= cost_[i]) {\n        st.pop_back();\n\
    \      }\n      int j = st.empty() ? w_ : st.back();\n      tail_[i] = static_cast<I>(j\
    \ - i) * cost_[i] + tail_[j];\n      st.push_back(i);\n      rmq_[w_ + i] = {cost_[i],\
    \ i};\n    }\n    for (int i = w_ - 1; i > 0; --i) {\n      rmq_[i] = std::min(rmq_[2\
    \ * i], rmq_[2 * i + 1]);\n    }\n  }\n  int window_cost(int i) const {\n    if\
    \ (i < 0 || i >= w_) {\n      throw std::out_of_range(\"window start\");\n   \
    \ }\n    return cost_[i];\n  }\n  I prefix_repair_total(int l, int r) const {\n\
    \    if (l < 0 || r < l || r > n_) {\n      throw std::out_of_range(\"range\"\
    );\n    }\n    if (r - l < k_) {\n      return 0;\n    }\n    int end = r - k_\
    \ + 1;\n    auto [c, m] = min_at(l, end);\n    return tail_[l] - tail_[m] + static_cast<I>(end\
    \ - m) * c;\n  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleMultiplierSubarrayPlan.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMultiplierSubarrayPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMultiplierSubarrayPlan.hpp.html\n\
    #line 5 \"daily/algorithm/SingleMultiplierSubarrayPlan.hpp\"\n#include <array>\n\
    #line 9 \"daily/algorithm/SingleMultiplierSubarrayPlan.hpp\"\n#include <optional>\n\
    #line 12 \"daily/algorithm/SingleMultiplierSubarrayPlan.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SingleMultiplierPlan {\n  std::int64_t score;\n  int l, r, mul_l,\
    \ mul_r;\n};\ninline SingleMultiplierPlan single_multiplier_subarray_plan(const\
    \ std::vector<int> &a,\n                                                     \
    \       int multiplier) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const I x = multiplier;\n  I mag = std::max<I>(1, x < 0 ?\
    \ -x : x), cap = std::numeric_limits<I>::max() / mag;\n  for (I v : a) {\n   \
    \ I d = v < 0 ? -v : v;\n    if (d > cap) {\n      throw std::overflow_error(\"\
    absolute sum bound\");\n    }\n    cap -= d;\n  }\n  std::array<std::optional<SingleMultiplierPlan>,\
    \ 3> dp;\n  SingleMultiplierPlan best{0, 0, 0, 0, 0};\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    I v = a[i];\n    std::array<std::optional<SingleMultiplierPlan>,\
    \ 3> next;\n    auto offer = [&](int j, SingleMultiplierPlan p) {\n      if (!next[j]\
    \ || p.score > next[j]->score) {\n        next[j] = p;\n      }\n      if (p.score\
    \ > best.score) {\n        best = p;\n      }\n    };\n    offer(0, {v, i, i +\
    \ 1, i + 1, i + 1});\n    offer(1, {x * v, i, i + 1, i, i + 1});\n    for (int\
    \ j = 0; j < 3; ++j) {\n      if (dp[j]) {\n        auto p = *dp[j];\n       \
    \ ++p.r;\n        if (j <= 1) {\n          auto z = p;\n          z.score += x\
    \ * v;\n          if (j == 0) {\n            z.mul_l = i;\n          }\n     \
    \     z.mul_r = i + 1;\n          offer(1, z);\n        }\n        p.score +=\
    \ v;\n        if (!j) {\n          p.mul_l = p.mul_r = i + 1;\n        }\n   \
    \     offer(j ? 2 : 0, p);\n      }\n    }\n    dp = next;\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoPaintOrderOmissions.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPaintOrderOmissions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPaintOrderOmissions.hpp.html\n\
    #line 11 \"daily/algorithm/TwoPaintOrderOmissions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PaintOmissionPair {\n  int covered, first, second;\n};\ninline PaintOmissionPair\
    \ two_paint_order_omissions(int n,\n                                         \
    \          const std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0 || a.size() < 2) {\n    throw std::invalid_argument(\"domain or number of\
    \ orders invalid\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2) {\n\
    \    throw std::length_error(\"domain too large\");\n  }\n  std::vector<int> diff(n\
    \ + 1), once(n + 1), twice(n + 1);\n  for (auto [l, r] : a) {\n    if (l < 0 ||\
    \ r > n || r <= l) {\n      throw std::invalid_argument(\"paint range\");\n  \
    \  }\n    ++diff[l];\n    --diff[r];\n  }\n  int c = 0, base = 0;\n  for (int\
    \ i = 0; i < n; ++i) {\n    c += diff[i];\n    base += (c > 0);\n    once[i +\
    \ 1] = once[i] + (c == 1);\n    twice[i + 1] = twice[i] + (c == 2);\n  }\n  PaintOmissionPair\
    \ best{-1, 0, 1};\n  for (int i = 0; i < (int)a.size(); ++i) {\n    for (int j\
    \ = 0; j < i; ++j) {\n      auto [l, r] = a[i];\n      auto [u, v] = a[j];\n \
    \     int x = std::max(l, u), y = std::min(r, v);\n      int rem =\n         \
    \ base - (once[r] - once[l]) - (once[v] - once[u]) - (x < y ? twice[y] - twice[x]\
    \ : 0);\n      if (rem > best.covered) {\n        best = {rem, j, i};\n      }\n\
    \    }\n  }\n  return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MexOverwriteMaximumSumPlan.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexOverwriteMaximumSumPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MexOverwriteMaximumSumPlan.hpp.html\n\
    #line 11 \"daily/algorithm/MexOverwriteMaximumSumPlan.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MexOverwriteMaximumPlan {\n  std::int64_t score = 0;\n  std::vector<std::pair<int,\
    \ int>> operations;\n};\ninline MexOverwriteMaximumPlan mex_overwrite_maximum_sum_plan(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > 18) {\n\
    \    throw std::length_error(\"at most 18 entries\");\n  }\n  const int n = (int)a.size();\n\
    \  for (int v : a) {\n    if (v < 0) {\n      throw std::invalid_argument(\"negative\
    \ entry\");\n    }\n  }\n  std::vector<I> dp(n + 1);\n  std::vector<int> from(n\
    \ + 1, -1);\n  for (int r = 1; r <= n; ++r) {\n    dp[r] = dp[r - 1] + a[r - 1];\n\
    \    for (int l = 0; l < r; ++l) {\n      I score = dp[l] + (r - l) * (r - l);\n\
    \      if (score > dp[r]) {\n        dp[r] = score;\n        from[r] = l;\n  \
    \    }\n    }\n  }\n  MexOverwriteMaximumPlan out;\n  out.score = dp[n];\n  auto\
    \ v = a;\n  auto apply = [&](int l, int r) {\n    unsigned bits = 0;\n    for\
    \ (int i = l; i < r; ++i) {\n      if (v[i] < r - l) {\n        bits |= 1U <<\
    \ v[i];\n      }\n    }\n    int mex = 0;\n    while ((bits >> mex) & 1U) {\n\
    \      ++mex;\n    }\n    std::fill(v.begin() + l, v.begin() + r, mex);\n    out.operations.emplace_back(l,\
    \ r);\n  };\n  auto prepare = [&](auto &&self, int l, int r) -> void {\n    if\
    \ (r - l == 1) {\n      if (v[l] != 0) {\n        apply(l, r);\n      }\n    \
    \  return;\n    }\n    self(self, l, r - 1);\n    apply(l, r);\n    self(self,\
    \ l, r - 1);\n  };\n  for (int r = n; r > 0;) {\n    int l = from[r];\n    if\
    \ (l < 0) {\n      --r;\n      continue;\n    }\n    if (!std::all_of(v.begin()\
    \ + l, v.begin() + r, [](int x) { return x == 0; })) {\n      apply(l, r);\n \
    \     if (v[l] != 0) {\n        apply(l, r);\n      }\n    }\n    prepare(prepare,\
    \ l, r);\n    apply(l, r);\n    r = l;\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/OrderedDoublingExponents.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDoublingExponents.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDoublingExponents.hpp.html\n\
    #line 5 \"daily/algorithm/OrderedDoublingExponents.hpp\"\n#include <bit>\n#line\
    \ 11 \"daily/algorithm/OrderedDoublingExponents.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct OrderedDoublingPlan {\n  std::int64_t operations = 0;\n  std::vector<std::int64_t>\
    \ exponent;\n};\ninline OrderedDoublingPlan ordered_doubling_exponents(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  OrderedDoublingPlan\
    \ out;\n  std::int64_t e = 0;\n  for (int i = 0; i < (int)a.size(); ++i) {\n \
    \   if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive entry\"\
    );\n    }\n    if (i) {\n      std::uint64_t u = a[i - 1], v = a[i];\n      int\
    \ d = static_cast<int>(std::bit_width(u)) - static_cast<int>(std::bit_width(v));\n\
    \      if (d >= 0 ? ((v << d) < u) : (v < (u << (-d)))) {\n        ++d;\n    \
    \  }\n      e = std::max<std::int64_t>(0, e + d);\n    }\n    if (e > std::numeric_limits<std::int64_t>::max()\
    \ - out.operations) {\n      throw std::overflow_error(\"doubling count\");\n\
    \    }\n    out.operations += e;\n    out.exponent.push_back(e);\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PointBonusSubarraySpectrum.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointBonusSubarraySpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PointBonusSubarraySpectrum.hpp.html\n\
    #line 10 \"daily/algorithm/PointBonusSubarraySpectrum.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t> point_bonus_subarray_spectrum(const std::vector<int>\
    \ &a, int x) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const int n = (int)a.size();\n  std::vector<I> best(n + 1,\
    \ std::numeric_limits<I>::min());\n  best[0] = 0;\n  for (int l = 0; l < n; ++l)\
    \ {\n    I sum = 0;\n    for (int r = l; r < n; ++r) {\n      sum += a[r];\n \
    \     int len = r - l + 1;\n      best[len] = std::max(best[len], sum);\n    }\n\
    \  }\n  std::vector<I> out(n + 1);\n  for (int k = 0; k <= n; ++k) {\n    for\
    \ (int len = 1; len <= n; ++len) {\n      int inside = x >= 0 ? std::min(k, len)\
    \ : std::max(0, k - (n - len));\n      out[k] = std::max(out[k], best[len] + static_cast<I>(inside)\
    \ * x);\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n#line 8 \"tests/sequence_transforms/range2_20.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#line 11 \"tests/sequence_transforms/range2_20.cpp\"\
    \n#include <numeric>\n#include <queue>\n#include <random>\n#line 15 \"tests/sequence_transforms/range2_20.cpp\"\
    \nusing namespace eez::daily;\nusing V = std::vector<int>;\nusing L = std::int64_t;\n\
    using P = std::pair<int, int>;\nconstexpr int mod = 998244353;\nstatic int prob(int\
    \ n, const std::vector<RandomPaintSegment> &a) {\n  L total = 0, den = 1;\n  for\
    \ (auto e : a) {\n    den = den * e.q % mod;\n  }\n  for (int mask = 0; mask <\
    \ (1 << (int)a.size()); ++mask) {\n    V counts(n);\n    L ways = 1;\n    for\
    \ (int i = 0; i < (int)a.size(); ++i) {\n      auto [l, r, p, q] = a[i];\n   \
    \   if (mask >> i & 1) {\n        ways = ways * p % mod;\n        while (l < r)\
    \ {\n          ++counts[l++];\n        }\n      } else {\n        ways = ways\
    \ * (q - p) % mod;\n      }\n    }\n    if (std::all_of(counts.begin(), counts.end(),\
    \ [](int x) { return x == 1; })) {\n      total = (total + ways) % mod;\n    }\n\
    \  }\n  L result = 1;\n  for (int b = mod - 2; b; b /= 2) {\n    if (b & 1) {\n\
    \      result = result * den % mod;\n    }\n    den = den * den % mod;\n  }\n\
    \  return static_cast<int>(total * result % mod);\n}\nstatic int fix(const V &a,\
    \ int l, int k) {\n  int best = k;\n  for (int off = -20; off <= 20; ++off) {\n\
    \    int wrong = 0;\n    for (int i = 0; i < k; ++i) {\n      wrong += a[l + i]\
    \ != off + i;\n    }\n    best = std::min(best, wrong);\n  }\n  return best;\n\
    }\nstatic L kadane_brute(const V &v) {\n  L best = 0;\n  for (int l = 0; l < (int)v.size();\
    \ ++l) {\n    L s = 0;\n    for (int r = l; r < (int)v.size(); ++r) {\n      s\
    \ += v[r];\n      best = std::max(best, s);\n    }\n  }\n  return best;\n}\nstatic\
    \ int covered(int n, const std::vector<P> &intervals, int x, int y) {\n  V c(n);\n\
    \  for (int i = 0; i < (int)intervals.size(); ++i) {\n    if (i != x && i != y)\
    \ {\n      auto [l, r] = intervals[i];\n      while (l < r) {\n        c[l++]\
    \ = 1;\n      }\n    }\n  }\n  return std::accumulate(c.begin(), c.end(), 0);\n\
    }\nstatic void mex(V &a, int l, int r) {\n  std::set<int> nums(a.begin() + l,\
    \ a.begin() + r);\n  int x = 0;\n  while (nums.count(x)) {\n    ++x;\n  }\n  std::fill(a.begin()\
    \ + l, a.begin() + r, x);\n}\nstatic int mex_brute(const V &a) {\n  int n = a.size(),\
    \ best = 0;\n  std::queue<V> q;\n  q.push(a);\n  std::set<V> seen{a};\n  while\
    \ (!q.empty()) {\n    V v = q.front();\n    q.pop();\n    best = std::max(best,\
    \ std::accumulate(v.begin(), v.end(), 0));\n    for (int l = 0; l < n; ++l) {\n\
    \      for (int r = l + 1; r <= n; ++r) {\n        auto u = v;\n        mex(u,\
    \ l, r);\n        if (seen.insert(u).second) {\n          q.push(u);\n       \
    \ }\n      }\n    }\n  }\n  return best;\n}\nint main() {\n  std::mt19937 rng(8181);\n\
    \  long long checks = 0;\n  for (int t = 0; t < 700; ++t) {\n    int n = 1 + rng()\
    \ % 7, m = rng() % 8;\n    std::vector<RandomPaintSegment> intervals;\n    std::vector<P>\
    \ cover;\n    for (int i = 0; i < m; ++i) {\n      int l = rng() % n, r = l +\
    \ 1 + rng() % (n - l), q = 1 + rng() % 3, p = rng() % (q + 1);\n      intervals.push_back({l,\
    \ r, p, q});\n      cover.emplace_back(l, r);\n    }\n    assert(exact_once_random_segment_cover(n,\
    \ intervals) == prob(n, intervals));\n    ++checks;\n    if (m >= 2) {\n     \
    \ auto z = two_paint_order_omissions(n, cover);\n      assert(0 <= z.first &&\
    \ z.first < z.second && z.second < m);\n      int best = 0;\n      for (int i\
    \ = 0; i < m; ++i) {\n        for (int j = 0; j < i; ++j) {\n          best =\
    \ std::max(best, covered(n, cover, i, j));\n        }\n      }\n      assert(best\
    \ == z.covered && covered(n, cover, z.first, z.second) == best);\n      ++checks;\n\
    \    }\n    V a(n);\n    for (int &x : a) {\n      x = (int)(rng() % 9) - 4;\n\
    \    }\n    int k = 1 + rng() % n;\n    ConsecutiveWindowRepairIndex q(a, k);\n\
    \    for (int i = 0; i + k <= n; ++i) {\n      assert(q.window_cost(i) == fix(a,\
    \ i, k));\n      ++checks;\n    }\n    for (int l = 0; l <= n; ++l) {\n      for\
    \ (int r = l; r <= n; ++r) {\n        int sum = 0;\n        for (int end = l +\
    \ k; end <= r; ++end) {\n          int b = k;\n          for (int s = l; s + k\
    \ <= end; ++s) {\n            b = std::min(b, fix(a, s, k));\n          }\n  \
    \        sum += b;\n        }\n        assert(q.prefix_repair_total(l, r) == sum);\n\
    \        ++checks;\n      }\n    }\n    int mult = (int)(rng() % 7) - 3;\n   \
    \ auto mplan = single_multiplier_subarray_plan(a, mult);\n    assert(0 <= mplan.l\
    \ && mplan.l <= mplan.mul_l && mplan.mul_l <= mplan.mul_r &&\n           mplan.mul_r\
    \ <= mplan.r && mplan.r <= n);\n    auto v = a;\n    for (int i = mplan.mul_l;\
    \ i < mplan.mul_r; ++i) {\n      v[i] *= mult;\n    }\n    assert(mplan.score\
    \ == std::accumulate(v.begin() + mplan.l, v.begin() + mplan.r, L(0)));\n    L\
    \ best = 0;\n    for (int l = 0; l <= n; ++l) {\n      for (int r = l; r <= n;\
    \ ++r) {\n        v = a;\n        for (int i = l; i < r; ++i) {\n          v[i]\
    \ *= mult;\n        }\n        best = std::max(best, kadane_brute(v));\n     \
    \ }\n    }\n    assert(best == mplan.score);\n    ++checks;\n    auto bonus =\
    \ point_bonus_subarray_spectrum(a, mult);\n    std::vector<L> b(n + 1);\n    for\
    \ (int mask = 0; mask < (1 << n); ++mask) {\n      v = a;\n      int used = 0;\n\
    \      for (int i = 0; i < n; ++i) {\n        if (mask >> i & 1) {\n         \
    \ v[i] += mult;\n          ++used;\n        }\n      }\n      b[used] = std::max(b[used],\
    \ kadane_brute(v));\n    }\n    assert(b == bonus);\n    ++checks;\n    for (int\
    \ &x : a) {\n      x = 1 + rng() % 9;\n    }\n    auto d = ordered_doubling_exponents(a);\n\
    \    std::vector<L> previous(22, 0), next(22);\n    for (int i = 0; i < n; ++i)\
    \ {\n      std::fill(next.begin(), next.end(), 1000000);\n      for (int e = 0;\
    \ e <= 21; ++e) {\n        L z = ((L)a[i]) << e;\n        if (!i) {\n        \
    \  next[e] = e;\n        } else {\n          for (int j = 0; j <= 21; ++j) {\n\
    \            if ((((L)a[i - 1]) << j) <= z) {\n              next[e] = std::min(next[e],\
    \ previous[j] + e);\n            }\n          }\n        }\n      }\n      previous\
    \ = next;\n    }\n    assert(d.operations == *std::min_element(previous.begin(),\
    \ previous.end()));\n    assert((int)d.exponent.size() == n &&\n           std::accumulate(d.exponent.begin(),\
    \ d.exponent.end(), L(0)) == d.operations);\n    for (int i = 1; i < n; ++i) {\n\
    \      assert(((L)a[i] << d.exponent[i]) >= ((L)a[i - 1] << d.exponent[i - 1]));\n\
    \    }\n    ++checks;\n  }\n  for (int t = 0; t < 130; ++t) {\n    int n = rng()\
    \ % 5;\n    V a(n);\n    for (int &x : a) {\n      x = rng() % 8;\n    }\n   \
    \ auto p = mex_overwrite_maximum_sum_plan(a);\n    assert(p.score == mex_brute(a));\n\
    \    for (auto [l, r] : p.operations) {\n      assert(l >= 0 && l < r && r <=\
    \ n);\n      mex(a, l, r);\n    }\n    assert(p.score == std::accumulate(a.begin(),\
    \ a.end(), L(0)));\n    ++checks;\n  }\n  auto maxplan = mex_overwrite_maximum_sum_plan(V(18));\n\
    \  assert(maxplan.score == 324 && maxplan.operations.size() < 500000);\n  assert(exact_once_random_segment_cover(0,\
    \ {}) == 1);\n  assert(point_bonus_subarray_spectrum({}, 2) == std::vector<L>{0});\n\
    \  std::cout << checks << \" independent checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ExactOnceRandomSegmentCover.hpp\"\n#include \"\
    daily/algorithm/ConsecutiveWindowRepairIndex.hpp\"\n#include \"daily/algorithm/SingleMultiplierSubarrayPlan.hpp\"\
    \n#include \"daily/algorithm/TwoPaintOrderOmissions.hpp\"\n#include \"daily/algorithm/MexOverwriteMaximumSumPlan.hpp\"\
    \n#include \"daily/algorithm/OrderedDoublingExponents.hpp\"\n#include \"daily/algorithm/PointBonusSubarraySpectrum.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using V = std::vector<int>;\nusing L = std::int64_t;\nusing P = std::pair<int,\
    \ int>;\nconstexpr int mod = 998244353;\nstatic int prob(int n, const std::vector<RandomPaintSegment>\
    \ &a) {\n  L total = 0, den = 1;\n  for (auto e : a) {\n    den = den * e.q %\
    \ mod;\n  }\n  for (int mask = 0; mask < (1 << (int)a.size()); ++mask) {\n   \
    \ V counts(n);\n    L ways = 1;\n    for (int i = 0; i < (int)a.size(); ++i) {\n\
    \      auto [l, r, p, q] = a[i];\n      if (mask >> i & 1) {\n        ways = ways\
    \ * p % mod;\n        while (l < r) {\n          ++counts[l++];\n        }\n \
    \     } else {\n        ways = ways * (q - p) % mod;\n      }\n    }\n    if (std::all_of(counts.begin(),\
    \ counts.end(), [](int x) { return x == 1; })) {\n      total = (total + ways)\
    \ % mod;\n    }\n  }\n  L result = 1;\n  for (int b = mod - 2; b; b /= 2) {\n\
    \    if (b & 1) {\n      result = result * den % mod;\n    }\n    den = den *\
    \ den % mod;\n  }\n  return static_cast<int>(total * result % mod);\n}\nstatic\
    \ int fix(const V &a, int l, int k) {\n  int best = k;\n  for (int off = -20;\
    \ off <= 20; ++off) {\n    int wrong = 0;\n    for (int i = 0; i < k; ++i) {\n\
    \      wrong += a[l + i] != off + i;\n    }\n    best = std::min(best, wrong);\n\
    \  }\n  return best;\n}\nstatic L kadane_brute(const V &v) {\n  L best = 0;\n\
    \  for (int l = 0; l < (int)v.size(); ++l) {\n    L s = 0;\n    for (int r = l;\
    \ r < (int)v.size(); ++r) {\n      s += v[r];\n      best = std::max(best, s);\n\
    \    }\n  }\n  return best;\n}\nstatic int covered(int n, const std::vector<P>\
    \ &intervals, int x, int y) {\n  V c(n);\n  for (int i = 0; i < (int)intervals.size();\
    \ ++i) {\n    if (i != x && i != y) {\n      auto [l, r] = intervals[i];\n   \
    \   while (l < r) {\n        c[l++] = 1;\n      }\n    }\n  }\n  return std::accumulate(c.begin(),\
    \ c.end(), 0);\n}\nstatic void mex(V &a, int l, int r) {\n  std::set<int> nums(a.begin()\
    \ + l, a.begin() + r);\n  int x = 0;\n  while (nums.count(x)) {\n    ++x;\n  }\n\
    \  std::fill(a.begin() + l, a.begin() + r, x);\n}\nstatic int mex_brute(const\
    \ V &a) {\n  int n = a.size(), best = 0;\n  std::queue<V> q;\n  q.push(a);\n \
    \ std::set<V> seen{a};\n  while (!q.empty()) {\n    V v = q.front();\n    q.pop();\n\
    \    best = std::max(best, std::accumulate(v.begin(), v.end(), 0));\n    for (int\
    \ l = 0; l < n; ++l) {\n      for (int r = l + 1; r <= n; ++r) {\n        auto\
    \ u = v;\n        mex(u, l, r);\n        if (seen.insert(u).second) {\n      \
    \    q.push(u);\n        }\n      }\n    }\n  }\n  return best;\n}\nint main()\
    \ {\n  std::mt19937 rng(8181);\n  long long checks = 0;\n  for (int t = 0; t <\
    \ 700; ++t) {\n    int n = 1 + rng() % 7, m = rng() % 8;\n    std::vector<RandomPaintSegment>\
    \ intervals;\n    std::vector<P> cover;\n    for (int i = 0; i < m; ++i) {\n \
    \     int l = rng() % n, r = l + 1 + rng() % (n - l), q = 1 + rng() % 3, p = rng()\
    \ % (q + 1);\n      intervals.push_back({l, r, p, q});\n      cover.emplace_back(l,\
    \ r);\n    }\n    assert(exact_once_random_segment_cover(n, intervals) == prob(n,\
    \ intervals));\n    ++checks;\n    if (m >= 2) {\n      auto z = two_paint_order_omissions(n,\
    \ cover);\n      assert(0 <= z.first && z.first < z.second && z.second < m);\n\
    \      int best = 0;\n      for (int i = 0; i < m; ++i) {\n        for (int j\
    \ = 0; j < i; ++j) {\n          best = std::max(best, covered(n, cover, i, j));\n\
    \        }\n      }\n      assert(best == z.covered && covered(n, cover, z.first,\
    \ z.second) == best);\n      ++checks;\n    }\n    V a(n);\n    for (int &x :\
    \ a) {\n      x = (int)(rng() % 9) - 4;\n    }\n    int k = 1 + rng() % n;\n \
    \   ConsecutiveWindowRepairIndex q(a, k);\n    for (int i = 0; i + k <= n; ++i)\
    \ {\n      assert(q.window_cost(i) == fix(a, i, k));\n      ++checks;\n    }\n\
    \    for (int l = 0; l <= n; ++l) {\n      for (int r = l; r <= n; ++r) {\n  \
    \      int sum = 0;\n        for (int end = l + k; end <= r; ++end) {\n      \
    \    int b = k;\n          for (int s = l; s + k <= end; ++s) {\n            b\
    \ = std::min(b, fix(a, s, k));\n          }\n          sum += b;\n        }\n\
    \        assert(q.prefix_repair_total(l, r) == sum);\n        ++checks;\n    \
    \  }\n    }\n    int mult = (int)(rng() % 7) - 3;\n    auto mplan = single_multiplier_subarray_plan(a,\
    \ mult);\n    assert(0 <= mplan.l && mplan.l <= mplan.mul_l && mplan.mul_l <=\
    \ mplan.mul_r &&\n           mplan.mul_r <= mplan.r && mplan.r <= n);\n    auto\
    \ v = a;\n    for (int i = mplan.mul_l; i < mplan.mul_r; ++i) {\n      v[i] *=\
    \ mult;\n    }\n    assert(mplan.score == std::accumulate(v.begin() + mplan.l,\
    \ v.begin() + mplan.r, L(0)));\n    L best = 0;\n    for (int l = 0; l <= n; ++l)\
    \ {\n      for (int r = l; r <= n; ++r) {\n        v = a;\n        for (int i\
    \ = l; i < r; ++i) {\n          v[i] *= mult;\n        }\n        best = std::max(best,\
    \ kadane_brute(v));\n      }\n    }\n    assert(best == mplan.score);\n    ++checks;\n\
    \    auto bonus = point_bonus_subarray_spectrum(a, mult);\n    std::vector<L>\
    \ b(n + 1);\n    for (int mask = 0; mask < (1 << n); ++mask) {\n      v = a;\n\
    \      int used = 0;\n      for (int i = 0; i < n; ++i) {\n        if (mask >>\
    \ i & 1) {\n          v[i] += mult;\n          ++used;\n        }\n      }\n \
    \     b[used] = std::max(b[used], kadane_brute(v));\n    }\n    assert(b == bonus);\n\
    \    ++checks;\n    for (int &x : a) {\n      x = 1 + rng() % 9;\n    }\n    auto\
    \ d = ordered_doubling_exponents(a);\n    std::vector<L> previous(22, 0), next(22);\n\
    \    for (int i = 0; i < n; ++i) {\n      std::fill(next.begin(), next.end(),\
    \ 1000000);\n      for (int e = 0; e <= 21; ++e) {\n        L z = ((L)a[i]) <<\
    \ e;\n        if (!i) {\n          next[e] = e;\n        } else {\n          for\
    \ (int j = 0; j <= 21; ++j) {\n            if ((((L)a[i - 1]) << j) <= z) {\n\
    \              next[e] = std::min(next[e], previous[j] + e);\n            }\n\
    \          }\n        }\n      }\n      previous = next;\n    }\n    assert(d.operations\
    \ == *std::min_element(previous.begin(), previous.end()));\n    assert((int)d.exponent.size()\
    \ == n &&\n           std::accumulate(d.exponent.begin(), d.exponent.end(), L(0))\
    \ == d.operations);\n    for (int i = 1; i < n; ++i) {\n      assert(((L)a[i]\
    \ << d.exponent[i]) >= ((L)a[i - 1] << d.exponent[i - 1]));\n    }\n    ++checks;\n\
    \  }\n  for (int t = 0; t < 130; ++t) {\n    int n = rng() % 5;\n    V a(n);\n\
    \    for (int &x : a) {\n      x = rng() % 8;\n    }\n    auto p = mex_overwrite_maximum_sum_plan(a);\n\
    \    assert(p.score == mex_brute(a));\n    for (auto [l, r] : p.operations) {\n\
    \      assert(l >= 0 && l < r && r <= n);\n      mex(a, l, r);\n    }\n    assert(p.score\
    \ == std::accumulate(a.begin(), a.end(), L(0)));\n    ++checks;\n  }\n  auto maxplan\
    \ = mex_overwrite_maximum_sum_plan(V(18));\n  assert(maxplan.score == 324 && maxplan.operations.size()\
    \ < 500000);\n  assert(exact_once_random_segment_cover(0, {}) == 1);\n  assert(point_bonus_subarray_spectrum({},\
    \ 2) == std::vector<L>{0});\n  std::cout << checks << \" independent checks passed\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/ExactOnceRandomSegmentCover.hpp
  - daily/algorithm/ConsecutiveWindowRepairIndex.hpp
  - daily/algorithm/SingleMultiplierSubarrayPlan.hpp
  - daily/algorithm/TwoPaintOrderOmissions.hpp
  - daily/algorithm/MexOverwriteMaximumSumPlan.hpp
  - daily/algorithm/OrderedDoublingExponents.hpp
  - daily/algorithm/PointBonusSubarraySpectrum.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_20.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_20.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_20.cpp
- /library/tests/sequence_transforms/range2_20.cpp.html
title: tests/sequence_transforms/range2_20.cpp
---
