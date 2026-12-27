---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTypeNeighborHappiness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTypeNeighborHappiness.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoTypeNeighborHappiness.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTypeNeighborHappiness.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTypeNeighborHappiness.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline int two_type_neighbor_happiness(int h, int\
    \ w, int intro, int extro) {\n  if (h < 0 || w < 0 || h > 5 || w > 5 || intro\
    \ < 0 || intro > 6 || extro < 0 || extro > 6) {\n    throw std::invalid_argument(\"\
    housing dimensions\");\n  }\n  if (!h || !w) {\n    return 0;\n  }\n  if (w >\
    \ h) {\n    std::swap(w, h);\n  }\n  int s = 1;\n  for (int i = 0; i < w; ++i)\
    \ {\n    s *= 3;\n  }\n  auto edge = [](int a, int b) { return !a || !b ? 0 :\
    \ a == b ? (a == 1 ? -60 : 40) : -10; };\n  std::vector<std::array<int, 5>> row(s);\n\
    \  std::vector<int> is(s), es(s), base(s), vert(s * s);\n  for (int i = 0; i <\
    \ s; ++i) {\n    int z = i;\n    for (int k = 0; k < w; ++k, z /= 3) {\n     \
    \ int v = z % 3;\n      row[i][k] = v;\n      is[i] += (v == 1);\n      es[i]\
    \ += (v == 2);\n      base[i] += (v == 1 ? 120 : v == 2 ? 40 : 0) + (k ? edge(v,\
    \ row[i][k - 1]) : 0);\n    }\n  }\n  for (int i = 0; i < s; ++i) {\n    for (int\
    \ j = 0; j < s; ++j) {\n      for (int k = 0; k < w; ++k) {\n        vert[i *\
    \ s + j] += edge(row[i][k], row[j][k]);\n      }\n    }\n  }\n  std::vector<int>\
    \ dp((intro + 1) * (extro + 1) * s, -1000000), next = dp;\n  auto id = [&](int\
    \ a, int b, int r) { return (a * (extro + 1) + b) * s + r; };\n  dp[0] = 0;\n\
    \  for (int step = 0; step < h; ++step) {\n    std::fill(next.begin(), next.end(),\
    \ -1000000);\n    for (int a = 0; a <= intro; ++a) {\n      for (int b = 0; b\
    \ <= extro; ++b) {\n        for (int prev = 0; prev < s; ++prev) {\n         \
    \ int x = dp[id(a, b, prev)];\n          if (x < 0) {\n            continue;\n\
    \          }\n          for (int j = 0; j < s; ++j) {\n            if (a + is[j]\
    \ <= intro && b + es[j] <= extro) {\n              auto &dst = next[id(a + is[j],\
    \ b + es[j], j)];\n              dst = std::max(dst, x + base[j] + vert[prev *\
    \ s + j]);\n            }\n          }\n        }\n      }\n    }\n    dp.swap(next);\n\
    \  }\n  return *std::max_element(dp.begin(), dp.end());\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoTypeNeighborHappiness.hpp
  requiredBy:
  - tests/sequence_grid2_33.cpp
  - tests/sequence_grid2_33_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTypeNeighborHappiness.hpp
layout: document
title: "\u96A3\u4EBA\u306B\u3088\u308B\u5F97\u70B9\u5909\u5316\u3092\u542B\u3080\u4E8C\
  \u7A2E\u306E\u4F4F\u4EBA\u306E\u6700\u9069\u914D\u7F6E\u3092\u6C42\u3081\u308B"
---

空の長方形盤に内向型を高々I人、外向型を高々E人配置する。基礎点は120・40、隣接辺の合計加点は内内−60、内外−10、外外+40とする。総得点の最大を求める。

## API

`two_type_neighbor_happiness(h,w,intro,extro)`。辺長5以下、各人数6以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoTypeNeighborHappiness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_type_neighbor_happiness(2,3,1,2)==240);
}
~~~
{% endraw %}

## 正当性

各セルを空・内・外の3通りで表した一行の状態を列挙する。現行内・現行と前行にまたがる辺を現行の追加時に一度ずつ足せば、前行とこれまでの使用人数だけで以降の選択を決められる。

## 計算量・制約

短辺を $B$、長辺を $A$、$S=3^B$ として時間 $O(S^2(B+A(I+1)(E+1)))$、空間 $O(S^2+S(I+1)(E+1))$。
