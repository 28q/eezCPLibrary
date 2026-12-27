---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SaddleFreeGridPermutations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SaddleFreeGridPermutations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SaddleFreeGridPermutations.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SaddleFreeGridPermutations.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SaddleFreeGridPermutations.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int saddle_free_grid_permutations(int h, int w) {\n  if (h < 1 ||\
    \ w < 1 || std::int64_t(h) * w > 1000000) {\n    throw std::invalid_argument(\"\
    dimensions\");\n  }\n  int n = h * w;\n  constexpr std::int64_t P = 998244353;\n\
    \  std::vector<std::int64_t> f(n + 1, 1);\n  for (int i = 1; i <= n; ++i) {\n\
    \    f[i] = f[i - 1] * i % P;\n  }\n  auto x = f[h + w - 1];\n  std::int64_t inv\
    \ = 1;\n  for (int e = P - 2; e; e /= 2) {\n    if (e % 2) {\n      inv = inv\
    \ * x % P;\n    }\n    x = x * x % P;\n  }\n  auto bad = f[n] * n % P * f[h -\
    \ 1] % P * f[w - 1] % P * inv % P;\n  return (f[n] + P - bad) % P;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SaddleFreeGridPermutations.hpp
  requiredBy:
  - tests/sequence_grid2_22.cpp
  - tests/sequence_grid2_22_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SaddleFreeGridPermutations.hpp
layout: document
title: "\u884C\u6700\u5C0F\u304B\u3064\u5217\u6700\u5927\u306E\u30BB\u30EB\u304C\u306A\
  \u3044\u9806\u5217\u76E4\u3092\u6570\u3048\u308B"
---

1から HW の相異なる整数を長方形に並べる。各セルが「同じ行にもっと小さい値がある」「同じ列にもっと大きい値がある」の少なくとも一方を満たす配置数を求める。

## API

`saddle_free_grid_permutations(h,w)`。正の縦横で100万マス以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SaddleFreeGridPermutations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(saddle_free_grid_permutations(2,2)==8);
}
~~~
{% endraw %}

## 正当性

違反セルは行最小かつ列最大で、二個あれば、一方の行と他方の列の交点で順序矛盾する。特定セルが違反するには、同行・同列の H+W−1 個の相対順位で、列の残りが全てそれより小さく、行の残りが全て大きい必要十分である。各場所の件数を足して全配置から引く。

## 計算量・制約

時間 $O(HW+\log p)$、空間 $O(HW)$。$p=998244353$。
