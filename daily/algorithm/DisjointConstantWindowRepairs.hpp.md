---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicWeightedQuantile.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u9806\u4F4D\u30FB\u4E2D\u592E\u5024\u3068\u7D76\
      \u5BFE\u504F\u5DEE\u306E\u52D5\u7684\u7BA1\u7406"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointConstantWindowRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointConstantWindowRepairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DisjointConstantWindowRepairs.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointConstantWindowRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointConstantWindowRepairs.hpp.html\n\
    #pragma once\n#include \"../data-structure/DynamicWeightedQuantile.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct ConstantWindowRepairPlan {\n  std::int64_t cost;\n\
    \  std::vector<std::pair<int, int>> start_value;\n};\ninline std::optional<ConstantWindowRepairPlan>\n\
    disjoint_constant_window_repairs(const std::vector<int> &a, int width, int k)\
    \ {\n  using I = std::int64_t;\n  if (width <= 0 || k < 0) {\n    throw std::invalid_argument(\"\
    invalid width or count\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k > n / width) {\n    return std::nullopt;\n  }\n  if\
    \ (!k) {\n    return ConstantWindowRepairPlan{0, {}};\n  }\n  std::vector<I> cost(n\
    \ - width + 1);\n  std::vector<int> val(cost.size());\n  DynamicWeightedQuantile\
    \ window;\n  for (int i = 0; i < n; ++i) {\n    window.add_weight(a[i]);\n   \
    \ if (i >= width) {\n      window.erase_weight(a[i - width]);\n    }\n    if (i\
    \ >= width - 1) {\n      int s = i - width + 1;\n      cost[s] = I(window.minimum_cost().lo);\n\
    \      val[s] = int(window.median_interval()->first);\n    }\n  }\n  constexpr\
    \ I inf = std::numeric_limits<I>::max();\n  std::vector<I> dp(n + 1);\n  std::vector<std::vector<bool>>\
    \ take(k, std::vector<bool>(n + 1));\n  for (int j = 0; j < k; ++j) {\n    std::vector<I>\
    \ next(n + 1, inf);\n    for (int i = 1; i <= n; ++i) {\n      next[i] = next[i\
    \ - 1];\n      if (i >= width && dp[i - width] != inf && dp[i - width] + cost[i\
    \ - width] < next[i]) {\n        next[i] = dp[i - width] + cost[i - width];\n\
    \        take[j][i] = true;\n      }\n    }\n    dp.swap(next);\n  }\n  ConstantWindowRepairPlan\
    \ out{dp[n], {}};\n  for (int i = n, j = k - 1; j >= 0;) {\n    if (take[j][i])\
    \ {\n      i -= width;\n      out.start_value.emplace_back(i, val[i]);\n     \
    \ --j;\n    } else {\n      --i;\n    }\n  }\n  std::reverse(out.start_value.begin(),\
    \ out.start_value.end());\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/DynamicWeightedQuantile.hpp
  isVerificationFile: false
  path: daily/algorithm/DisjointConstantWindowRepairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointConstantWindowRepairs.hpp
layout: document
title: "\u6307\u5B9A\u5E45\u306E\u975E\u4EA4\u5DEE\u533A\u9593\u3092\u305D\u308C\u305E\
  \u308C\u4E00\u5B9A\u5024\u306B\u3059\u308B\u6700\u5C11\u5909\u66F4\u91CF\u3092\u6C42\
  \u3081\u308B"
---

整数列から長さ $W$ の交わらない区間を $K$ 本選ぶ。それぞれを一定値にするための単位加減算の回数を最小化する。

## API

`eez::daily::disjoint_constant_window_repairs(a,width,k)`

最少 cost と、各選択の (start,value) を返す。不可能な本数なら nullopt。 区間ごとに異なる値を選べる。点の再使用は不可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 座標64ビット固定で $O(N+NK)$ 時間、復元込みで $O(N+NK)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DisjointConstantWindowRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=disjoint_constant_window_repairs({1,4,4,9},2,1); assert(q && q->cost==0 && q->start_value.front().first==1);
}
~~~

## 成立する理由

固定窓内の最適修正値は中央値。既存の重み付き順位木を窓に合わせて動かし費用を得る。本数別DPでは末尾の位置を使わない場合と、直前 W 個を1本にする場合を比較する。

**関連問題：** [LC3505](https://leetcode.com/problems/minimum-operations-to-make-elements-within-k-subarrays-equal/)
