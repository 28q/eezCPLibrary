---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoRepeatMonotonePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRepeatMonotonePaths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NoRepeatMonotonePaths.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NoRepeatMonotonePaths.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRepeatMonotonePaths.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int no_repeat_monotone_paths(const Matrix &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (h < 1 || w < 1 || h > 10 || w > 10) {\n    throw std::invalid_argument(\"\
    size 1..10\");\n  }\n  std::vector<int> path;\n  auto rec = [&](auto &&self, int\
    \ r, int c) -> int {\n    auto v = a[r][c];\n    if (std::find(path.begin(), path.end(),\
    \ v) != path.end()) {\n      return 0;\n    }\n    if (r == h - 1 && c == w -\
    \ 1) {\n      return 1;\n    }\n    path.push_back(v);\n    int ans = 0;\n   \
    \ if (r + 1 < h) {\n      ans += self(self, r + 1, c);\n    }\n    if (c + 1 <\
    \ w) {\n      ans += self(self, r, c + 1);\n    }\n    path.pop_back();\n    return\
    \ ans;\n  };\n  return rec(rec, 0, 0);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoRepeatMonotonePaths.hpp
  requiredBy:
  - tests/sequence_grid2_12_samples.cpp
  - tests/sequence_grid2_12.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoRepeatMonotonePaths.hpp
layout: document
title: "\u540C\u3058\u5024\u306E\u30BB\u30EB\u3092\u4E8C\u5EA6\u8E0F\u307E\u306A\u3044\
  \u53F3\u4E0B\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
---

10×10以下の整数盤の左上から右下へ右・下移動し、踏んだセルの値がすべて相異なる経路の総数を求める。

## API

`no_repeat_monotone_paths(a)`。値は任意の32bit整数。開始セル・到着セルも重複判定に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoRepeatMonotonePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(no_repeat_monotone_paths({{1,1},{2,3}})==1);
}
~~~
{% endraw %}

## 正当性

経路を1歩ずつ延長し、すでに使った値を保持する。値を再訪した経路は延長しても適格にならず、安全に枝を打ち切れる。到着時に1を足すと全適格経路を一度ずつ数える。

## 計算量・制約

最悪時間 $O(\binom{H+W}{H}(H+W))$、補助領域 $O(H+W)$。$H,W\le10$。
