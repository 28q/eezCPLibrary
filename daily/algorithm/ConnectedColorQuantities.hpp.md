---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedColorQuantities.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedColorQuantities.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConnectedColorQuantities.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedColorQuantities.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedColorQuantities.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix connected_color_quantities(int h, int w, const std::vector<int>\
    \ &counts) {\n  if (h < 0 || w < 0 || std::int64_t(h) * w >= std::numeric_limits<int>::max())\
    \ {\n    throw std::invalid_argument(\"dimensions\");\n  }\n  int S = h * w, used\
    \ = 0;\n  for (int x : counts) {\n    if (x <= 0 || x > S - used) {\n      throw\
    \ std::invalid_argument(\"color counts\");\n    }\n    used += x;\n  }\n  if (used\
    \ != S) {\n    throw std::invalid_argument(\"total\");\n  }\n  Matrix a(h, std::vector<std::int32_t>(w));\n\
    \  int i = 0, color = 0;\n  for (int cnt : counts) {\n    ++color;\n    while\
    \ (cnt--) {\n      int r = i / w, c = i % w;\n      a[r][r % 2 ? w - 1 - c : c]\
    \ = color;\n      ++i;\n    }\n  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConnectedColorQuantities.hpp
  requiredBy:
  - tests/sequence_grid2_21_samples.cpp
  - tests/sequence_grid2_21.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConnectedColorQuantities.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u306E\u5404\u8272\u3092\u9023\u7D50\u306B\u3057\u3066\
  \u76E4\u3092\u5857\u308A\u5206\u3051\u308B"
---

色ごとの正の個数が与えられ、それらの和が盤面積に一致する。各色をちょうどその個数だけ使い、それぞれの色が四連結になる盤を構成する。

## API

`connected_color_quantities(h,w,counts)`。返す色は1始まり。空盤は空の counts のみ可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedColorQuantities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=connected_color_quantities(2,2,{1,3}); assert(a[0][0]==1 && a[1][0]==2);
}
~~~
{% endraw %}

## 正当性

各行の走査方向を交互にして全マスを結ぶ一本の隣接路を作る。各色をその路上の連続区間に塗れば、区間長が必要個数になり、各色はその部分路で連結になる。

## 計算量・制約

時間 $O(HW+K)$、出力を含む空間 $O(HW)$（$K$ は色数）。
