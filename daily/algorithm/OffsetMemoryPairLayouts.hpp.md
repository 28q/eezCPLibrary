---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_48.cpp
    title: tests/sequence_grid2_48.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_48_samples.cpp
    title: tests/sequence_grid2_48_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OffsetMemoryPairLayouts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OffsetMemoryPairLayouts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OffsetMemoryPairLayouts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OffsetMemoryPairLayouts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OffsetMemoryPairLayouts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t offset_memory_pair_layouts(int h, int w, const std::vector<Cell>\
    \ &offsets) {\n  if (h < 1 || w < 1 || std::int64_t(h) * w > 20) {\n    throw\
    \ std::invalid_argument(\"one to twenty cells\");\n  }\n  int n = h * w;\n  if\
    \ (n % 2) {\n    return 0;\n  }\n  std::vector<unsigned> adj(n);\n  for (int i\
    \ = 0; i < n; ++i) {\n    for (auto k : offsets) {\n      std::int64_t r = std::int64_t(i\
    \ / w) + k.r, c = std::int64_t(i % w) + k.c;\n      if (r >= 0 && r < h && c >=\
    \ 0 && c < w) {\n        int j = int(r) * w + int(c);\n        if (i != j) {\n\
    \          adj[i] |= 1U << j;\n          adj[j] |= 1U << i;\n        }\n     \
    \ }\n    }\n  }\n  std::vector<std::int64_t> dp(1U << n, -1);\n  dp[0] = 1;\n\
    \  auto cnt = [&](auto &&self, unsigned s) -> std::int64_t {\n    if (dp[s] >=\
    \ 0) {\n      return dp[s];\n    }\n    int i = std::countr_zero(s);\n    unsigned\
    \ rest = s ^ (1U << i), m = rest & adj[i];\n    std::int64_t ans = 0;\n    while\
    \ (m) {\n      unsigned b = m & (~m + 1);\n      ans += self(self, rest ^ b);\n\
    \      m -= b;\n    }\n    return dp[s] = ans;\n  };\n  return cnt(cnt, (1U <<\
    \ n) - 1);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OffsetMemoryPairLayouts.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OffsetMemoryPairLayouts.hpp
layout: document
title: "\u6307\u5B9A\u76F8\u5BFE\u4F4D\u7F6E\u3092\u6E80\u305F\u3059\u795E\u7D4C\u8870\
  \u5F31\u306E\u30DA\u30A2\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
---

長方形盤に同じ札の組を並べる。各組の2マスの差が許可された変位またはその逆であるとき、札名の付け替えを同一視した全マスのペア分割数を求める。

## API

`offset_memory_pair_layouts(h,w,offsets)`。20セルまで、重複や逆向きの変位は二重に数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OffsetMemoryPairLayouts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(offset_memory_pair_layouts(2,2,{{0,1},{1,0}})==2);
}
~~~
{% endraw %}

## 正当性

未使用の最小位置を常に先に取り、その相手だけを全探索する。各無名分割にはその選択列が一意で、未使用マスクに対する答えを再利用できる。

## 計算量・制約

セル数 $V$、入力変位数 $D$ に対し時間 $O(VD+V2^V)$、空間 $O(2^V+V)$。
