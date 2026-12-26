---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SkylineHeightIncreases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkylineHeightIncreases.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SkylineHeightIncreases.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SkylineHeightIncreases.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkylineHeightIncreases.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SkylineIncrease {\n  std::int64_t total_increase;\n  Matrix board;\n\
    };\ninline SkylineIncrease skyline_height_increases(Matrix a) {\n  auto [h, w]\
    \ = detail::shape(a);\n  if (!h || !w) {\n    throw std::invalid_argument(\"empty\"\
    );\n  }\n  std::vector<std::int32_t> row(h, std::numeric_limits<std::int32_t>::min()),\n\
    \      col(w, std::numeric_limits<std::int32_t>::min());\n  for (int i = 0; i\
    \ < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      row[i] = std::max(row[i],\
    \ a[i][j]);\n      col[j] = std::max(col[j], a[i][j]);\n    }\n  }\n  std::int64_t\
    \ total = 0;\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j)\
    \ {\n      auto height = std::min(row[i], col[j]);\n      total += std::int64_t(height)\
    \ - a[i][j];\n      a[i][j] = height;\n    }\n  }\n  return {total, std::move(a)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SkylineHeightIncreases.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SkylineHeightIncreases.hpp
layout: document
title: "\u5404\u884C\u30FB\u5404\u5217\u306E\u30B9\u30AB\u30A4\u30E9\u30A4\u30F3\u3092\
  \u4FDD\u3063\u305F\u307E\u307E\u5EFA\u7269\u3092\u6700\u5927\u9650\u306B\u9AD8\u304F\
  \u3059\u308B"
---

各セルの建物の高さを与える。任意のセルの高さを増やせるが、各行と各列の最大高度は変えてはいけない。増やせる総量の最大値と、それを実現する最終盤を求める。

## API

`skyline_height_increases(a)`。縦横正。高さは符号付き32ビット。変更には高さを減らす操作は含まない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SkylineHeightIncreases.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=skyline_height_increases({{3,0},{1,2}});
    assert(a.total_increase==3&&(a.board==Matrix{{3,2},{2,2}}));
}
~~~
{% endraw %}

## 正当性

各セルの高さは元の行最大と列最大のどちらも超えられない。両者の小さい方は元の高さ以上であるため、全セルを一斉にこの上限まで上げれば、元の極大値を失わず、成分ごとに最大である。

## 計算量・制約

時間 $O(HW)$、結果盤以外の領域 $O(H+W)$。
