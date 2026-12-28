---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CylindricalOtherContinents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CylindricalOtherContinents.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CylindricalOtherContinents.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CylindricalOtherContinents.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CylindricalOtherContinents.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CylindricalContinents {\n  int home;\n  std::vector<std::pair<int,\
    \ Cell>> other;\n};\ninline CylindricalContinents cylindrical_other_continents(const\
    \ Bits &a, Cell s) {\n  auto [h, w] = detail::shape(a);\n  if (s.r < 0 || s.r\
    \ >= h || s.c < 0 || s.c >= w) {\n    throw std::out_of_range(\"origin\");\n \
    \ }\n  char land = a[s.r][s.c];\n  std::vector<bool> seen(h * w);\n  auto flood\
    \ = [&](int p) {\n    std::vector<int> q{p};\n    seen[p] = true;\n    for (std::size_t\
    \ j = 0; j < q.size(); ++j) {\n      for (int d = 0; d < 4; ++d) {\n        int\
    \ r = q[j] / w + detail::dr[d], c = q[j] % w + detail::dc[d];\n        if (c <\
    \ 0) {\n          c = w - 1;\n        } else if (c == w) {\n          c = 0;\n\
    \        }\n        if (r >= 0 && r < h && a[r][c] == land && !seen[r * w + c])\
    \ {\n          seen[r * w + c] = true;\n          q.push_back(r * w + c);\n  \
    \      }\n      }\n    }\n    return int(q.size());\n  };\n  CylindricalContinents\
    \ z{flood(s.r * w + s.c), {}};\n  for (int p = 0; p < h * w; ++p) {\n    if (!seen[p]\
    \ && a[p / w][p % w] == land) {\n      z.other.push_back({flood(p), {p / w, p\
    \ % w}});\n    }\n  }\n  std::stable_sort(z.other.begin(), z.other.end(),\n  \
    \                 [](auto &u, auto &v) { return u.first > v.first; });\n  return\
    \ z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CylindricalOtherContinents.hpp
  requiredBy:
  - tests/sequence_grid2_47_samples.cpp
  - tests/sequence_grid2_47.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CylindricalOtherContinents.hpp
layout: document
title: "\u5DE6\u53F3\u304C\u3064\u306A\u304C\u308B\u5730\u56F3\u3067\u73FE\u5728\u5730\
  \u4EE5\u5916\u306E\u540C\u5730\u5F62\u5927\u9678\u3092\u5217\u6319\u3059\u308B"
---

左右端がつながり上下端はつながらない文字地図で、現在位置と同じ文字の四連結領域を調べる。現在の大陸と、それ以外の大陸の面積・代表点を求める。

## API

`cylindrical_other_continents(board,source)`。水平だけwrap。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CylindricalOtherContinents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("axaxa");assert(cylindrical_other_continents(b,{0,0}).other[0].first==1);
}
~~~
{% endraw %}

## 正当性

現在地から開始して同文字の領域を一度だけ探索する。その後未訪問の同文字を順に探索し、水平辺のみ剰余で反対端に接続する。

## 計算量・制約

セル数 $V$、他成分数 $C$ に対し時間 $O(V+C\log C)$、空間 $O(V)$。
