---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedMonotonePrize.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedMonotonePrize.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BudgetedMonotonePrize.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedMonotonePrize.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedMonotonePrize.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::optional<std::int64_t>> budgeted_monotone_prize(const\
    \ Matrix &a,\n                                                               \
    \         const Matrix &v, int cap) {\n  auto [h, w] = detail::shape(a);\n  if\
    \ (detail::shape(v) != detail::Shape{h, w} || cap < 0 ||\n      cap == std::numeric_limits<int>::max())\
    \ {\n    throw std::invalid_argument(\"shape/budget\");\n  }\n  using I = std::int64_t;\n\
    \  const I neg = std::numeric_limits<I>::min();\n  std::vector<std::optional<I>>\
    \ z(cap + 1);\n  if (!h || !w) {\n    return z;\n  }\n  std::vector<std::vector<I>>\
    \ d(w, std::vector<I>(cap + 1, neg));\n  for (int i = 0; i < h; ++i) {\n    for\
    \ (int j = 0; j < w; ++j) {\n      int fee = a[i][j];\n      if (fee < 0) {\n\
    \        throw std::invalid_argument(\"negative fee\");\n      }\n      std::vector<I>\
    \ next(cap + 1, neg);\n      if (i == 0 && j == 0) {\n        if (fee <= cap)\
    \ {\n          next[fee] = v[i][j];\n        }\n      } else {\n        for (int\
    \ c = fee; c <= cap; ++c) {\n          I best = std::max(d[j][c - fee], j ? d[j\
    \ - 1][c - fee] : neg);\n          if (best != neg) {\n            next[c] = best\
    \ + v[i][j];\n          }\n        }\n      }\n      d[j].swap(next);\n    }\n\
    \  }\n  I best = neg;\n  for (int c = 0; c <= cap; ++c) {\n    best = std::max(best,\
    \ d.back()[c]);\n    if (best != neg) {\n      z[c] = best;\n    }\n  }\n  return\
    \ z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedMonotonePrize.hpp
  requiredBy:
  - tests/sequence_grid2_42.cpp
  - tests/sequence_grid2_42_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedMonotonePrize.hpp
layout: document
title: "\u4F7F\u7528\u4E88\u7B97\u5225\u306B\u53F3\u4E0B\u7D4C\u8DEF\u306E\u6700\u5927\
  \u8CDE\u91D1\u3092\u6C42\u3081\u308B"
---

盤面の各セルに非負の通過費と整数の賞金がある。左上から右下へ、右か下の一歩だけで移動する。出発・到着を含む総費用を予算以下にし、賞金総和を最大化する。

## API

`budgeted_monotone_prize(cost,prize,cap)`。負賞金・費用0を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BudgetedMonotonePrize.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(2,1)),b(2,std::vector<int>(2,4)); auto z=budgeted_monotone_prize(a,b,3); assert(!z[2] && z[3]==12);
}
~~~
{% endraw %}

## 正当性

各セルと正確な費用ごとに直上または直左の最適値を選び、自セルの費用と得点を加える。終点の配列の累積最大を取れば上限制約の答えになる。

## 計算量・制約

予算 $K$ に対して時間 $O(HW(K+1))$、空間 $O(W(K+1))$。
