---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ValueTollFallingPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueTollFallingPath.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ValueTollFallingPath.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueTollFallingPath.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueTollFallingPath.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TollFall {\n  std::int64_t cost;\n  std::vector<int> columns;\n};\n\
    inline std::optional<TollFall> value_toll_falling_path(const Matrix &a, const\
    \ Matrix &toll) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    return\
    \ {};\n  }\n  for (auto &row : toll) {\n    if (int(row.size()) != w) {\n    \
    \  throw std::invalid_argument(\"toll width\");\n    }\n    for (int x : row)\
    \ {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative toll\"\
    );\n      }\n    }\n  }\n  for (int r = 0; r < h; ++r) {\n    for (int v : a[r])\
    \ {\n      if (v < 0 || (r + 1 < h && std::size_t(v) >= toll.size())) {\n    \
    \    throw std::invalid_argument(\"tile value\");\n      }\n    }\n  }\n  using\
    \ I = std::int64_t;\n  std::vector<I> prev(a[0].begin(), a[0].end()), next(w);\n\
    \  std::vector<int> parent(h * w);\n  for (int r = 1; r < h; ++r) {\n    for (int\
    \ c = 0; c < w; ++c) {\n      next[c] = INT64_MAX;\n      for (int j = 0; j <\
    \ w; ++j) {\n        I v = prev[j] + toll[a[r - 1][j]][c] + a[r][c];\n       \
    \ if (v < next[c]) {\n          next[c] = v;\n          parent[r * w + c] = j;\n\
    \        }\n      }\n    }\n    prev.swap(next);\n  }\n  int c = std::min_element(prev.begin(),\
    \ prev.end()) - prev.begin();\n  TollFall out{prev[c], std::vector<int>(h)};\n\
    \  for (int r = h - 1; r >= 0; --r) {\n    out.columns[r] = c;\n    if (r) {\n\
    \      c = parent[r * w + c];\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ValueTollFallingPath.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ValueTollFallingPath.hpp
layout: document
title: "\u51FA\u767A\u30BB\u30EB\u5024\u3068\u6B21\u306E\u5217\u3067\u901A\u884C\u6599\
  \u304C\u6C7A\u307E\u308B\u6700\u5B89\u964D\u4E0B\u8DEF"
---

各行で一つずつセルを選び、最上段から最下段へ進む。訪問セルの値と、直前の値ごとに定められた次の列への通行料の和を最小化する。

## API

`value_toll_falling_path(grid,tolls)`。各セル値は非負。最終行以外の値は tolls の行番号でもある。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ValueTollFallingPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{0,1},{3,2}}, toll{{5,1},{7,4}}; auto p=value_toll_falling_path(a,toll); assert(p && p->cost==3 && p->columns[1]==1);
}
~~~
{% endraw %}

## 正当性

一つ前の行の最小費用に、元セル値と到着列で指定する通行料、および到着セルの値を加える。最後の移動元を全列試すことで各終点の最適値と親が得られる。

## 計算量・制約

時間 $O(HW^2+TW)$、空間 $O(HW)$。$T$ は通行料表の行数。
