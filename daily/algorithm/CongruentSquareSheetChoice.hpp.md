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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CongruentSquareSheetChoice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CongruentSquareSheetChoice.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CongruentSquareSheetChoice.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CongruentSquareSheetChoice.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CongruentSquareSheetChoice.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SquareSheetChoice {\n  std::size_t sheet;\n  int rows, cols, num,\
    \ den;\n};\ninline SquareSheetChoice congruent_square_sheet_choice(const std::vector<std::pair<int,\
    \ int>> &a,\n                                                       int k) {\n\
    \  using I = std::int64_t;\n  if (a.empty() || k < 1 || k > 1000000) {\n    throw\
    \ std::invalid_argument(\"sheets/count\");\n  }\n  SquareSheetChoice best{0, 0,\
    \ 0, 0, 1};\n  for (std::size_t i = 0; i < a.size(); ++i) {\n    auto [w, h] =\
    \ a[i];\n    if (w < 1 || h < 1 || w > 1000000 || h > 1000000) {\n      throw\
    \ std::invalid_argument(\"sheet\");\n    }\n    for (int c = 1; c <= k; ++c) {\n\
    \      int r = (k + c - 1) / c;\n      int p = w, d = c;\n      if (I(h) * c <\
    \ I(w) * r) {\n        p = h;\n        d = r;\n      }\n      if (I(best.num)\
    \ * d < I(p) * best.den) {\n        best = {i, r, c, p, d};\n      }\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CongruentSquareSheetChoice.hpp
  requiredBy:
  - tests/sequence_grid2_48.cpp
  - tests/sequence_grid2_48_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CongruentSquareSheetChoice.hpp
layout: document
title: "\u5019\u88DC\u9577\u65B9\u5F62\u304B\u3089 K \u500B\u306E\u540C\u30B5\u30A4\
  \u30BA\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u3092\u5207\u308A\u51FA\u3059\u6700\u5927\
  \u8FBA\u9577"
---

候補の長方形原紙から1枚を選び、同じ向きで辺が紙に平行な正方形をK個、重ならずに切り出す。達成可能な最大辺長が最大の原紙と行列配置を求める。

## API

`congruent_square_sheet_choice(sheets,k)`。空候補・0枚は不可。同値は最初の原紙。寸法とKは1..100万。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CongruentSquareSheetChoice.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto q=congruent_square_sheet_choice({{10,20},{40,8}},4);assert(q.sheet==1&&q.num==8*q.den);
}
~~~
{% endraw %}

## 正当性

辺sの正方形は最大 floor(W/s)×floor(H/s) 個。左下座標を幅s・高さsの箱に分類すると同じ箱の2枚は重なる（等号境界は半開）。したがって格子配置が最適。列数を1..Kで試し、必要行数を切り上げる。

## 計算量・制約

原紙数 $N$ について時間 $O(NK)$、空間 $O(1)$。
