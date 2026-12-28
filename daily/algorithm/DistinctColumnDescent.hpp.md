---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColumnDescent.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColumnDescent.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctColumnDescent.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColumnDescent.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColumnDescent.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ColumnDescent {\n  std::int64_t value;\n  std::vector<int> columns;\n\
    };\ninline std::optional<ColumnDescent> distinct_column_descent(const Matrix &a)\
    \ {\n  auto [h, w] = detail::shape(a);\n  if (!h) {\n    return ColumnDescent{0,\
    \ {}};\n  }\n  if (!w || (w == 1 && h > 1)) {\n    return {};\n  }\n  std::vector<std::int64_t>\
    \ d(a[0].begin(), a[0].end()), e(w);\n  std::vector<std::pair<int, int>> best(h);\n\
    \  for (int i = 0; i < h; ++i) {\n    int m = -1, s = -1;\n    for (int j = 0;\
    \ j < w; ++j) {\n      if (m < 0 || d[j] < d[m]) {\n        s = m;\n        m\
    \ = j;\n      } else if (s < 0 || d[j] < d[s]) {\n        s = j;\n      }\n  \
    \  }\n    best[i] = {m, s};\n    if (i + 1 < h) {\n      for (int j = 0; j < w;\
    \ ++j) {\n        e[j] = d[j == m ? s : m] + a[i + 1][j];\n      }\n      d.swap(e);\n\
    \    }\n  }\n  int j = best.back().first;\n  ColumnDescent z{d[j], std::vector<int>(h)};\n\
    \  for (int i = h - 1; i >= 0; --i) {\n    z.columns[i] = j;\n    if (i) {\n \
    \     j = j == best[i - 1].first ? best[i - 1].second : best[i - 1].first;\n \
    \   }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctColumnDescent.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctColumnDescent.hpp
layout: document
title: "\u524D\u6BB5\u3067\u9078\u3093\u3060\u5217\u3092\u907F\u3051\u3066\u5404\u884C\
  \u4E00\u3064\u3092\u53D6\u308B\u6700\u5C0F\u548C\u3068\u7D4C\u8DEF\u3092\u6C42\u3081\
  \u308B"
---

整数行列の各行から一つ選び、連続する二行で同じ列を使わないという条件の下で、選択値の総和を最小化する。

## API

`distinct_column_descent(matrix)`。負数と同額の候補を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctColumnDescent.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{1,3}); a.emplace_back(std::initializer_list<int>{1,7}); auto z=distinct_column_descent(a); assert(z && z->value==4 && z->columns[0]==1);
}
~~~
{% endraw %}

## 正当性

前段コストの最小列と、それとは別の次点列だけを記憶する。遷移先が最小列と同じなら次点、異なれば最小を選ぶのが最適。各段の二列を保存して逆順に復元できる。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(H+W)$。
