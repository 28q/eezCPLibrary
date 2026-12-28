---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TargetColorFloodFive.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetColorFloodFive.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TargetColorFloodFive.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetColorFloodFive.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetColorFloodFive.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\nstruct FiveFloodResult {\n  int cells;\n  std::array<int,\
    \ 5> colors;\n};\ninline FiveFloodResult target_color_flood_five(const Matrix\
    \ &a, int target) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w || h >\
    \ 8 || w > 8 || target < 1 || target > 6) {\n    throw std::invalid_argument(\"\
    board\");\n  }\n  using U = std::uint64_t;\n  std::array<U, 7> colors{};\n  std::array<U,\
    \ 64> adj{};\n  for (int p = 0; p < h * w; ++p) {\n    int x = a[p / w][p % w];\n\
    \    if (x < 1 || x > 6) {\n      throw std::invalid_argument(\"color\");\n  \
    \  }\n    colors[x] |= U(1) << p;\n    for (int d = 0; d < 4; ++d) {\n      int\
    \ r = p / w + detail::dr[d], c = p % w + detail::dc[d];\n      if (r >= 0 && r\
    \ < h && c >= 0 && c < w) {\n        adj[p] |= U(1) << (r * w + c);\n      }\n\
    \    }\n  }\n  auto grow = [&](U s, int c) {\n    U todo = s;\n    while (todo)\
    \ {\n      int p = std::countr_zero(todo);\n      todo &= todo - 1;\n      U fresh\
    \ = adj[p] & colors[c] & ~s;\n      s |= fresh;\n      todo |= fresh;\n    }\n\
    \    return s;\n  };\n  FiveFloodResult z{-1, {}};\n  std::array<int, 5> seq{};\n\
    \  auto dfs = [&](auto &&self, int i, U s) -> void {\n    if (i == 4) {\n    \
    \  seq[i] = target;\n      int k = std::popcount(grow(s, target));\n      if (k\
    \ > z.cells) {\n        z = {k, seq};\n      }\n      return;\n    }\n    for\
    \ (int c = 1; c <= 6; ++c) {\n      seq[i] = c;\n      self(self, i + 1, grow(s,\
    \ c));\n    }\n  };\n  dfs(dfs, 0, grow(1, a[0][0]));\n  return z;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TargetColorFloodFive.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TargetColorFloodFive.hpp
layout: document
title: "\u5DE6\u4E0A\u306E\u9023\u7D50\u6210\u5206\u3092\u4E94\u56DE\u5857\u308A\u66FF\
  \u3048\u6307\u5B9A\u8272\u306B\u306A\u308B\u6700\u5927\u9762\u7A4D\u3092\u6C42\u3081\
  \u308B"
---

六色の格子で、左上の同色四連結領域を任意の色に置き換える。同色に接すれば結合する。五手後に指定色の領域をどこまで広げられるかを求める。

## API

`target_color_flood_five(a,target)`。最大8×8、色1..6。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TargetColorFloodFive.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{1,2,3});assert(target_color_flood_five(a,3).cells==3);
}
~~~
{% endraw %}

## 正当性

領域の外の色は不変で、領域は減らない。次の色により連結する外部セルを加える。最初の四手は全列挙し最後を目標色に固定すれば十分。

## 計算量・制約

セル数 $V\le64$。時間 $O(6^4V)$、空間 $O(V)$。
