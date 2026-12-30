---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableDividerSquareHole.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemovableDividerSquareHole.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RemovableDividerSquareHole.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableDividerSquareHole.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemovableDividerSquareHole.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DividerSquare {\n  int side;\n  Cell corner;\n};\ninline DividerSquare\
    \ removable_divider_square_hole(int h, int w, std::vector<int> rows,\n       \
    \                                            std::vector<int> cols) {\n  if (h\
    \ <= 0 || w <= 0) {\n    throw std::invalid_argument(\"size\");\n  }\n  auto run\
    \ = [](int n, std::vector<int> &v) {\n    std::sort(v.begin(), v.end());\n   \
    \ int last = -1, len = 0, best = 0, first = 0;\n    for (auto x : v) {\n     \
    \ if (x <= 0 || x >= n) {\n        throw std::invalid_argument(\"internal line\"\
    );\n      }\n      if (x == last) {\n        continue;\n      }\n      len = last\
    \ == x - 1 ? len + 1 : 1;\n      last = x;\n      if (len > best) {\n        best\
    \ = len;\n        first = x - len;\n      }\n    }\n    return std::pair{best\
    \ + 1, first};\n  };\n  auto [a, r] = run(h, rows);\n  auto [b, c] = run(w, cols);\n\
    \  return {std::min(a, b), {r, c}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RemovableDividerSquareHole.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RemovableDividerSquareHole.hpp
layout: document
title: "\u9023\u7D9A\u3057\u3066\u64A4\u53BB\u3067\u304D\u308B\u6C34\u5E73\u30FB\u5782\
  \u76F4\u5883\u754C\u304B\u3089\u6700\u5927\u6B63\u65B9\u5F62\u9818\u57DF\u3092\u6C42\
  \u3081\u308B"
---

単位格子の長方形で、指定された内部の水平線・垂直線だけを全長にわたって除去できる。仕切りを含まない正方形の一区画の最大辺長を求める。

## API

`removable_divider_square_hole(h,w,row_lines,col_lines)`。H,Wは単位セル数、仕切り番号iはセルi−1とiの間（1以上）。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RemovableDividerSquareHole.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=removable_divider_square_hole(3,4,{1,2},{2,3}); assert(v.side==3 && v.corner.c==1);
}
~~~
{% endraw %}

## 正当性

辺長Sには連続するS−1本の内部仕切りを取り除く必要があり、それで十分。各軸で除去可能線の最大連続長を求め、短い方の長さに1を足す。

## 計算量・制約

除去候補が計 $K$ 本のとき時間 $O(K\log(K+2))$、空間 $O(K)$。
