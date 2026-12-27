---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundaryMaxColorHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundaryMaxColorHistogram.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoundaryMaxColorHistogram.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundaryMaxColorHistogram.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundaryMaxColorHistogram.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::map<int, std::int64_t> boundary_max_color_histogram(const std::vector<int>\
    \ &left,\n                                                                const\
    \ std::vector<int> &top) {\n  if (left.empty() || top.empty() || left[0] != top[0])\
    \ {\n    throw std::invalid_argument(\"boundaries\");\n  }\n  using I = std::int64_t;\n\
    \  if (left.size() > std::size_t(std::numeric_limits<int>::max()) ||\n      top.size()\
    \ > std::size_t(std::numeric_limits<int>::max())) {\n    throw std::length_error(\"\
    boundaries\");\n  }\n  std::map<int, I> out;\n  std::map<int, std::pair<I, I>>\
    \ f;\n  ++out[left[0]];\n  int m = std::numeric_limits<int>::min();\n  for (std::size_t\
    \ i = 1; i < left.size(); ++i) {\n    ++out[left[i]];\n    m = std::max(m, left[i]);\n\
    \    ++f[m].first;\n  }\n  m = std::numeric_limits<int>::min();\n  for (std::size_t\
    \ j = 1; j < top.size(); ++j) {\n    ++out[top[j]];\n    m = std::max(m, top[j]);\n\
    \    ++f[m].second;\n  }\n  I r = 0, c = 0, last = 0;\n  for (auto [v, z] : f)\
    \ {\n    r += z.first;\n    c += z.second;\n    I now = r * c;\n    if (now >\
    \ last) {\n      out[v] += now - last;\n    }\n    last = now;\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundaryMaxColorHistogram.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundaryMaxColorHistogram.hpp
layout: document
title: "\u4E0A\u30FB\u5DE6\u306E\u6700\u5927\u8272\u3092\u4F1D\u64AD\u3059\u308B\u5DE8\
  \u5927\u76E4\u306E\u8272\u5225\u9762\u7A4D\u3092\u6C42\u3081\u308B"
---

一列目と一行目の色番号を固定し、内部を上と左の色の大きい方で埋める。全マスを展開せず、各色の出現数を求める。

## API

`boundary_max_color_histogram(left,top)`。両辺は非空で左上の値が一致する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoundaryMaxColorHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto f=boundary_max_color_histogram({9,1},{9,2}); assert(f[9]==1 && f[2]==2);
}
~~~
{% endraw %}

## 正当性

内部の色は、左端と上端それぞれの先頭セルを除く接頭最大値のうち大きい方。値 x 以下の内部マス数は、両接頭最大が x 以下の行数と列数の積になる。値順に増分を取り固定境界分を足す。

## 計算量・制約

時間 $O((H+W)\log(H+W))$、空間 $O(H+W)$。
