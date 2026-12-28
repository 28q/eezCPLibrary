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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualDisjointClearSquares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualDisjointClearSquares.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualDisjointClearSquares.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualDisjointClearSquares.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualDisjointClearSquares.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ClearSquarePair {\n  int side;\n  Cell a, b;\n};\ninline std::optional<ClearSquarePair>\
    \ equal_disjoint_clear_squares(const Bits &g) {\n  auto [h, w] = detail::bits(g);\n\
    \  Matrix d(h, std::vector<int>(w));\n  for (int i = h - 1; i >= 0; --i) {\n \
    \   for (int j = w - 1; j >= 0; --j) {\n      if (g[i][j] == '1') {\n        d[i][j]\
    \ =\n            1 +\n            ((i + 1 < h && j + 1 < w) ? std::min({d[i +\
    \ 1][j], d[i][j + 1], d[i + 1][j + 1]}) : 0);\n      }\n    }\n  }\n  auto possible\
    \ = [&](int s) -> std::optional<ClearSquarePair> {\n    Cell minr{h, 0}, maxr{-1,\
    \ 0}, minc{0, w}, maxc{0, -1};\n    for (int i = 0; i < h; ++i) {\n      for (int\
    \ j = 0; j < w; ++j) {\n        if (d[i][j] >= s) {\n          Cell p{i, j};\n\
    \          if (i < minr.r) {\n            minr = p;\n          }\n          if\
    \ (i > maxr.r) {\n            maxr = p;\n          }\n          if (j < minc.c)\
    \ {\n            minc = p;\n          }\n          if (j > maxc.c) {\n       \
    \     maxc = p;\n          }\n        }\n      }\n    }\n    if (maxr.r - minr.r\
    \ >= s) {\n      return ClearSquarePair{s, minr, maxr};\n    }\n    if (maxc.c\
    \ - minc.c >= s) {\n      return ClearSquarePair{s, minc, maxc};\n    }\n    return\
    \ {};\n  };\n  int lo = 0, hi = std::min(h, w) + 1;\n  while (lo + 1 < hi) {\n\
    \    int m = (lo + hi) / 2;\n    if (possible(m)) {\n      lo = m;\n    } else\
    \ {\n      hi = m;\n    }\n  }\n  if (!lo) {\n    return {};\n  }\n  return possible(lo);\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualDisjointClearSquares.hpp
  requiredBy:
  - tests/sequence_grid2_42_samples.cpp
  - tests/sequence_grid2_42.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualDisjointClearSquares.hpp
layout: document
title: "\u969C\u5BB3\u7269\u76E4\u306B\u7F6E\u3051\u308B\u540C\u3058\u5927\u304D\u3055\
  \u306E\u975E\u4EA4\u5DEE\u6B63\u65B9\u5F62\u4E8C\u500B\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

利用可能セルだけで埋まった同じ辺長の二つの軸平行正方形を盤内に置く。セルを共有しないという条件で辺長を最大化し、二つの左上座標を求める。

## API

`equal_disjoint_clear_squares(bits)`。1が利用可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualDisjointClearSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b(2,std::string(4,'1')); auto z=equal_disjoint_clear_squares(b); assert(z && z->side==2);
}
~~~
{% endraw %}

## 正当性

各セルを左上にした最大の空き正方形をDPする。辺長sで利用可能な左上候補のうち、行の最大と最小、または列の最大と最小の差がs以上なら二枚を分離できる。この条件は辺長について単調。

## 計算量・制約

時間 $O(HW\log(\min(H,W)+1))$、空間 $O(HW)$。
