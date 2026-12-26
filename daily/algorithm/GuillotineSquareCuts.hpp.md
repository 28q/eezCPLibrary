---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_16.cpp
    title: tests/sequence_grid2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_16_samples.cpp
    title: tests/sequence_grid2_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuillotineSquareCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuillotineSquareCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GuillotineSquareCuts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GuillotineSquareCuts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuillotineSquareCuts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct IntegerRectCut {\n  int top, left, height, width;\n  bool horizontal;\n\
    \  int offset;\n};\ninline std::vector<IntegerRectCut> guillotine_square_cuts(int\
    \ h, int w) {\n  if (h < 1 || w < 1 || h > 500 || w > 500) {\n    throw std::invalid_argument(\"\
    size 1..500\");\n  }\n  std::vector<std::vector<int>> d(h + 1, std::vector<int>(w\
    \ + 1)), split = d;\n  for (int a = 1; a <= h; ++a) {\n    for (int b = 1; b <=\
    \ w; ++b) {\n      if (a == b) {\n        continue;\n      }\n      int best =\
    \ a * b;\n      for (int t = 1; t <= a / 2; ++t) {\n        int v = d[t][b] +\
    \ d[a - t][b] + 1;\n        if (v < best) {\n          best = v;\n          split[a][b]\
    \ = t;\n        }\n      }\n      for (int t = 1; t <= b / 2; ++t) {\n       \
    \ int v = d[a][t] + d[a][b - t] + 1;\n        if (v < best) {\n          best\
    \ = v;\n          split[a][b] = -t;\n        }\n      }\n      d[a][b] = best;\n\
    \    }\n  }\n  std::vector<IntegerRectCut> out;\n  auto walk = [&](auto &&self,\
    \ int y, int x, int a, int b) -> void {\n    int p = split[a][b];\n    if (p >\
    \ 0) {\n      out.push_back({y, x, a, b, true, p});\n      self(self, y, x, p,\
    \ b);\n      self(self, y + p, x, a - p, b);\n    } else if (p < 0) {\n      p\
    \ = -p;\n      out.push_back({y, x, a, b, false, p});\n      self(self, y, x,\
    \ a, p);\n      self(self, y, x + p, a, b - p);\n    }\n  };\n  walk(walk, 0,\
    \ 0, h, w);\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GuillotineSquareCuts.hpp
  requiredBy:
  - tests/sequence_grid2_16.cpp
  - tests/sequence_grid2_16_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuillotineSquareCuts.hpp
layout: document
title: "\u9577\u65B9\u5F62\u3092\u4E00\u8FBA\u5E73\u884C\u306E\u76F4\u7DDA\u5207\u308A\
  \u3060\u3051\u3067\u6B63\u65B9\u5F62\u306B\u3059\u308B\u6700\u5C11\u5207\u65AD\u5217"
---

整数辺長の長方形から、毎回一つの切片を端から端まで直線で二つの整数辺長長方形に切る。全切片が正方形となる最少切断数と順番を求める。

## API

`guillotine_square_cuts(h,w)`。返す各要素の top,left,height,width はその時点の切片、horizontal と offset がその内部での切断方向と距離。縦横1..500。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GuillotineSquareCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=guillotine_square_cuts(3,5);
    assert(p.size()==3);
}
~~~
{% endraw %}

## 正当性

最初の切断の向きと位置を全て試すと、2枚の切片を正方形にする部分問題は独立となる。各寸法の最少値を小さい順に確定し、選んだ分割を親→子の順に再現すれば合法な切断列になる。

## 計算量・制約

時間 $O(HW(H+W))$、領域 $O(HW)$。
