---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineHeightMowing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineHeightMowing.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LineHeightMowing.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LineHeightMowing.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineHeightMowing.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::pair<std::vector<int>, std::vector<int>>>\nline_height_mowing(const\
    \ Matrix &a, int initial) {\n  auto [h, w] = detail::shape(a);\n  std::vector<int>\
    \ r(h, INT32_MIN), c(w, INT32_MIN);\n  for (int i = 0; i < h; ++i) {\n    for\
    \ (int j = 0; j < w; ++j) {\n      if (a[i][j] > initial) {\n        return {};\n\
    \      }\n      r[i] = std::max(r[i], a[i][j]);\n      c[j] = std::max(c[j], a[i][j]);\n\
    \    }\n  }\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j)\
    \ {\n      if (std::min(r[i], c[j]) != a[i][j]) {\n        return {};\n      }\n\
    \    }\n  }\n  if (!w) {\n    std::fill(r.begin(), r.end(), initial);\n  }\n \
    \ return std::pair{r, c};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LineHeightMowing.hpp
  requiredBy:
  - tests/sequence_grid2_29.cpp
  - tests/sequence_grid2_29_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineHeightMowing.hpp
layout: document
title: "\u884C\u3068\u5217\u3092\u4E00\u5B9A\u9AD8\u3055\u3067\u5208\u308A\u8FBC\u3093\
  \u3067\u76EE\u6A19\u306E\u829D\u751F\u3092\u4F5C\u308B"
---

全マス同じ初期高さの芝生に対し、行または列を選んで設定値より高い部分だけを刈る。目標高さを実現できるかと、可能な場合の刈高を求める。

## API

`line_height_mowing(target,initial)`。目標高度は初期値以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LineHeightMowing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!line_height_mowing({{2,2},{2,1}},3)); assert(line_height_mowing({{2,2},{1,1}},2));
}
~~~
{% endraw %}

## 正当性

各行の刈高はその行の目標最大値以上、各列も同様。それぞれを許される最小の値に設定した結果は両者の小さい方。これでも目標より高いセルを下げると、同じ行か列の別の目標を壊す。

## 計算量・制約

時間 $O(HW)$、空間 $O(H+W)$。
