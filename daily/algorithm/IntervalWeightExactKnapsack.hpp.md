---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWeightExactKnapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWeightExactKnapsack.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IntervalWeightExactKnapsack.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWeightExactKnapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWeightExactKnapsack.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <deque>\n#include <limits>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\n\
    interval_weight_exact_knapsack(const std::vector<std::array<int, 3>> &a, int weight)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (weight\
    \ < 0) {\n    throw std::invalid_argument(\"negative target\");\n  }\n  if (weight\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"weight\
    \ too large\");\n  }\n  using I = std::int64_t;\n  constexpr I neg = std::numeric_limits<I>::min();\n\
    \  std::vector<I> dp(weight + 1, neg);\n  dp[0] = 0;\n  for (auto [l, r, v] :\
    \ a) {\n    if (l < 0 || r < l) {\n      throw std::invalid_argument(\"weight\
    \ limits\");\n    }\n    auto next = dp;\n    std::deque<int> q;\n    for (int\
    \ w = 0; w <= weight; ++w) {\n      while (!q.empty() && q.front() < w - r) {\n\
    \        q.pop_front();\n      }\n      if (w >= l && dp[w - l] != neg) {\n  \
    \      while (!q.empty() && dp[q.back()] <= dp[w - l]) {\n          q.pop_back();\n\
    \        }\n        q.push_back(w - l);\n      }\n      if (!q.empty()) {\n  \
    \      next[w] = std::max(next[w], dp[q.front()] + v);\n      }\n    }\n    dp.swap(next);\n\
    \  }\n  if (dp[weight] == neg) {\n    return std::nullopt;\n  }\n  return dp[weight];\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalWeightExactKnapsack.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalWeightExactKnapsack.hpp
layout: document
title: "\u9078\u3093\u3060\u5404\u9805\u306E\u91CD\u307F\u3092\u533A\u9593\u5185\u3067\
  \u8ABF\u6574\u3059\u308B\u53B3\u5BC6\u7DCF\u91CD\u91CF\u30CA\u30C3\u30D7\u30B5\u30C3\
  \u30AF"
---

品物ごとに重量の上下限と価値が決まる。選んだ品物の重量を各区間内の整数に調整し、総重量をちょうど $W$ にする最大価値を求める。

## API

`eez::daily::interval_weight_exact_knapsack(items,weight)`

達成できる最大価値を int64_t で返し、不可能なら nullopt。 品物は {最低重量,最高重量,価値} で一品一回。重量 0 の品物、負の価値にも対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(W+1))$ 時間、$O(W+1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalWeightExactKnapsack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(interval_weight_exact_knapsack({ {2,4,5},{3,5,7} },8)==12);
}
~~~

## 成立する理由

品物の重量を全列挙せず、各目標重量から逆算した前段の連続範囲の最大値を使う。範囲両端は目標重量と同じ速さで動くため、単調 deque で各品物を線形時間で反映できる。

**関連問題：** [Typical90-037](https://atcoder.jp/contests/typical90/tasks/typical90_ak)
