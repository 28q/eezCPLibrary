---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientGrowthTargetPrizes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotientGrowthTargetPrizes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/QuotientGrowthTargetPrizes.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotientGrowthTargetPrizes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientGrowthTargetPrizes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct QuotientGrowthRewards {\n  std::int64_t reward = 0;\n  std::vector<int>\
    \ point_cost;\n};\ninline QuotientGrowthRewards quotient_growth_target_prizes(const\
    \ std::vector<int> &a,\n                                                     \
    \      const std::vector<int> &prize,\n                                      \
    \                     int budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != prize.size() || budget < 0) {\n    throw std::invalid_argument(\"length or\
    \ budget\");\n  }\n  int b = 1;\n  for (int x : a) {\n    if (x < 1 || x > 100000)\
    \ {\n      throw std::invalid_argument(\"goal outside supported range\");\n  \
    \  }\n    b = std::max(b, x);\n  }\n  std::vector<int> dist(b + 1, b + 1);\n \
    \ dist[1] = 0;\n  for (int v = 1; v < b; ++v) {\n    for (int x = 1; x <= v;)\
    \ {\n      int g = v / x;\n      if (v + g <= b) {\n        dist[v + g] = std::min(dist[v\
    \ + g], dist[v] + 1);\n      }\n      x = v / g + 1;\n    }\n  }\n  QuotientGrowthRewards\
    \ out;\n  std::int64_t useful = 0;\n  for (int x : a) {\n    out.point_cost.push_back(dist[x]);\n\
    \    useful += dist[x];\n  }\n  int k = static_cast<int>(std::min<std::int64_t>(budget,\
    \ useful));\n  std::vector<std::int64_t> dp(static_cast<std::size_t>(k) + 1);\n\
    \  for (int i = 0; i < (int)a.size(); ++i) {\n    if (prize[i] < 0) {\n      throw\
    \ std::invalid_argument(\"negative prize\");\n    }\n    int w = out.point_cost[i];\n\
    \    for (int j = k; j >= w; --j) {\n      dp[j] = std::max(dp[j], dp[j - w] +\
    \ prize[i]);\n    }\n  }\n  out.reward = dp[k];\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuotientGrowthTargetPrizes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuotientGrowthTargetPrizes.hpp
layout: document
title: "\u81EA\u5206\u306E\u5546\u3092\u8DB3\u3059\u70B9\u66F4\u65B0\u3067\u6307\u5B9A\
  \u5024\u306E\u7372\u5F97\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
---

全一列の一項 $v$ に $\lfloor v/x\rfloor$（$x$ は正整数）を足せる。合計予算内で、指定値と一致した位置の非負報酬和を最大化する。

## API

`eez::daily::quotient_growth_target_prizes(target,prize,budget)`

最大報酬と、各指定値を一から作る最少手数。 指定値は $1$ 以上 $10^5$ 以下の int。予算・報酬は非負の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(B\sqrt B+NK)$ 時間、$O(B+N+K)$ 空間。$B$ は最大指定値、$K$ は予算と全最少手数和の小さい方。

## 使用例

~~~cpp
#include "daily/algorithm/QuotientGrowthTargetPrizes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=quotient_growth_target_prizes({1,3,4},{2,5,9},2); assert(p.reward==11);
}
~~~

## 成立する理由

有効な操作で値は厳密に増える。始点ごとに異なる商の範囲をまとめて距離を更新すれば、各目標の最短距離が得られる。点同士は干渉しないのでその手数を重さにした 0–1 ナップサックで十分。

**関連問題：** [CF1633D](https://codeforces.com/contest/1633/problem/D)
