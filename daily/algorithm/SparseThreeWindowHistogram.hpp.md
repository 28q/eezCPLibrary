---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseThreeWindowHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseThreeWindowHistogram.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseThreeWindowHistogram.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseThreeWindowHistogram.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseThreeWindowHistogram.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <set>\nnamespace eez::daily::board {\ninline std::array<std::int64_t,\
    \ 10> sparse_three_window_histogram(int h, int w,\n                          \
    \                                        const std::vector<Cell> &black) {\n \
    \ if (h < 0 || w < 0) {\n    throw std::invalid_argument(\"size\");\n  }\n  std::set<std::pair<int,\
    \ int>> seen;\n  std::map<std::pair<int, int>, int> counts;\n  for (auto p : black)\
    \ {\n    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w || !seen.emplace(p.r,\
    \ p.c).second) {\n      throw std::invalid_argument(\"black cell\");\n    }\n\
    \    for (int i = 0; i < 3; ++i) {\n      for (int j = 0; j < 3; ++j) {\n    \
    \    int r = p.r - i, c = p.c - j;\n        if (r >= 0 && c >= 0 && r <= h - 3\
    \ && c <= w - 3) {\n          ++counts[{r, c}];\n        }\n      }\n    }\n \
    \ }\n  std::array<std::int64_t, 10> out{};\n  out[0] = std::int64_t(std::max(h\
    \ - 2, 0)) * std::max(w - 2, 0) -\n           static_cast<std::int64_t>(counts.size());\n\
    \  for (auto const &item : counts) {\n    ++out[item.second];\n  }\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseThreeWindowHistogram.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseThreeWindowHistogram.hpp
layout: document
title: "\u758E\u306A\u9ED2\u30BB\u30EB\u76E4\u30673\xD73\u7A93\u4E2D\u306E\u9ED2\u30BB\
  \u30EB\u6570\u5206\u5E03\u3092\u6C42\u3081\u308B"
---

縦横が大きな盤と相異なる黒セル座標を与える。含む黒セル数が0..9個の各場合について、該当する3×3窓の配置数を求める。

## API

`sparse_three_window_histogram(h,w,black)`。添字は0始まり。3×3が入らなければ全て0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseThreeWindowHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=sparse_three_window_histogram(4,4,{{0,0}});
    assert(z[0]==3 && z[1]==1);
}
~~~
{% endraw %}

## 正当性

各黒セルを含む窓の左上は高々9通りしかない。その座標だけのカウンタを増やすと正個数のすべての窓が計数できる。全配置数から正個数窓の数を引けば0個の区分も得られる。

## 計算量・制約

$P$ 個の印に対して時間 $O(P\log P)$、領域 $O(P)$。
