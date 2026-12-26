---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerCoasterTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerCoasterTour.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CornerCoasterTour.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerCoasterTour.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerCoasterTour.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CornerCoaster {\n  std::string moves;\n  std::int64_t score = 0;\n\
    \  std::optional<Cell> skipped;\n};\ninline CornerCoaster corner_coaster_tour(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw\
    \ std::invalid_argument(\"empty\");\n  }\n  CornerCoaster x;\n  for (int r = 0;\
    \ r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] <= 0) {\n\
    \        throw std::invalid_argument(\"positive scores required\");\n      }\n\
    \      x.score += a[r][c];\n      if (!(h & 1) && !(w & 1) && ((r + c) & 1) &&\n\
    \          (!x.skipped || a[r][c] < a[x.skipped->r][x.skipped->c])) {\n      \
    \  x.skipped = Cell{r, c};\n      }\n    }\n  }\n  auto repeat = [&](char ch,\
    \ int n) { x.moves.append(n, ch); };\n  if (h & 1) {\n    for (int r = 0; r <\
    \ h; ++r) {\n      repeat((r & 1) ? 'L' : 'R', w - 1);\n      if (r + 1 < h) {\n\
    \        repeat('D', 1);\n      }\n    }\n  } else if (w & 1) {\n    for (int\
    \ c = 0; c < w; ++c) {\n      repeat((c & 1) ? 'U' : 'D', h - 1);\n      if (c\
    \ + 1 < w) {\n        repeat('R', 1);\n      }\n    }\n  } else {\n    int y =\
    \ x.skipped->r / 2 * 2, col = x.skipped->c / 2 * 2;\n    x.score -= a[x.skipped->r][x.skipped->c];\n\
    \    for (int r = 0; r < y; r += 2) {\n      repeat('R', w - 1);\n      repeat('D',\
    \ 1);\n      repeat('L', w - 1);\n      repeat('D', 1);\n    }\n    for (int c\
    \ = 0; c < col; c += 2) {\n      x.moves += \"DRUR\";\n    }\n    x.moves += (x.skipped->r\
    \ == y ? \"DR\" : \"RD\");\n    for (int c = col + 2; c < w; c += 2) {\n     \
    \ x.moves += \"RURD\";\n    }\n    for (int r = y + 2; r < h; r += 2) {\n    \
    \  repeat('D', 1);\n      repeat('L', w - 1);\n      repeat('D', 1);\n      repeat('R',\
    \ w - 1);\n    }\n  }\n  return x;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerCoasterTour.hpp
  requiredBy:
  - tests/sequence_grid2_11.cpp
  - tests/sequence_grid2_11_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerCoasterTour.hpp
layout: document
title: "\u6B63\u5F97\u70B9\u306E\u683C\u5B50\u3092\u5DE6\u4E0A\u304B\u3089\u53F3\u4E0B\
  \u3078\u91CD\u8907\u306A\u3057\u3067\u5DE1\u308B\u6700\u5927\u5F97\u70B9\u7D4C\u8DEF"
---

全セルに正の得点がある長方形で、左上から右下まで上下左右に移動し各セルを高々一度訪問する。総得点が最大となる移動列を構成する。

## API

`corner_coaster_tour(a)`。方向文字 U,R,D,L。得点には出発・到着セルを含む。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerCoasterTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=corner_coaster_tour({{5,2},{4,3}});
    assert(t.score==12 && t.moves=="DR");
}
~~~
{% endraw %}

## 正当性

一辺が奇数なら蛇行で全域を覆える。両辺が偶数のとき両端は同色なので、逆色セルを最低1個外す必要がある。その色で最安のセルを選び、対象外の2行帯を蛇行し、対象帯では2列ずつジグザグに通ることでその1セルだけを避けられる。

## 計算量・制約

時間 $O(HW)$、移動列以外の補助領域 $O(1)$。
