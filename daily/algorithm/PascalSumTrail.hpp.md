---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PascalSumTrail.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PascalSumTrail.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PascalSumTrail.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PascalSumTrail.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PascalSumTrail.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> pascal_sum_trail(int n) {\n  if (n < 1 || n > 1000000000)\
    \ {\n    throw std::invalid_argument(\"Pascal target\");\n  }\n  std::vector<Cell>\
    \ p;\n  if (n <= 30) {\n    for (int r = 0; r < n; ++r) {\n      p.push_back({r,\
    \ 0});\n    }\n    return p;\n  }\n  unsigned mask = static_cast<unsigned>(n -\
    \ 30);\n  bool left = true;\n  for (int r = 0; r < 30; ++r) {\n    if ((mask >>\
    \ r) & 1U) {\n      for (int t = 0; t <= r; ++t) {\n        p.push_back({r, left\
    \ ? t : r - t});\n      }\n      left = !left;\n    } else {\n      p.push_back({r,\
    \ left ? 0 : r});\n    }\n  }\n  for (int r = 30; r < 30 + std::popcount(mask);\
    \ ++r) {\n    p.push_back({r, left ? 0 : r});\n  }\n  return p;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PascalSumTrail.hpp
  requiredBy:
  - tests/sequence_grid2_28.cpp
  - tests/sequence_grid2_28_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PascalSumTrail.hpp
layout: document
title: "\u4E8C\u9805\u4FC2\u6570\u306E\u548C\u3092\u6307\u5B9A\u3057\u305F\u30D1\u30B9\
  \u30AB\u30EB\u4E09\u89D2\u5F62\u306E\u81EA\u5DF1\u56DE\u907F\u8DEF"
---

整数 N に対し、パスカル三角形の頂点から隣接6方向に進み、同じマスを二度使わず、通る二項係数の総和が N となる500マス以内の道を構成する。

## API

`pascal_sum_trail(n)`。1≤N≤10⁹。最短性は要求しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PascalSumTrail.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=pascal_sum_trail(1000000000); assert((p.front()==Cell{0,0}) && p.size()<=500);
}
~~~
{% endraw %}

## 正当性

最初の30行では N−30 のビットが立つ行だけ横断し、それ以外は端を1マス通る。第 r 行の横断和は2ʳ、非横断は1である。横断行の個数だけ最後に端を足すと合計が N になり、隣接と再訪禁止を保つ。

## 計算量・制約

出力長 $L$ として時間 $O(L)$、出力を除く空間 $O(1)$。長さは最大 $1+\cdots+30+30=495$。
