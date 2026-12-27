---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMaximumRaster.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMaximumRaster.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WindowMaximumRaster.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMaximumRaster.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMaximumRaster.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <deque>\n\
    namespace eez::daily::board {\nstruct WindowMaxRaster {\n  Matrix values;\n  std::int64_t\
    \ sum;\n};\ninline WindowMaxRaster window_maximum_raster(const Matrix &a, int\
    \ rh, int cw) {\n  auto [h, w] = detail::shape(a);\n  if (rh <= 0 || cw <= 0)\
    \ {\n    throw std::invalid_argument(\"window\");\n  }\n  if (rh > h || cw > w)\
    \ {\n    return {{}, 0};\n  }\n  int z = w - cw + 1;\n  Matrix horizontal(h, std::vector<int>(z)),\
    \ out(h - rh + 1, std::vector<int>(z));\n  for (int r = 0; r < h; ++r) {\n   \
    \ std::deque<int> q;\n    for (int c = 0; c < w; ++c) {\n      while (!q.empty()\
    \ && q.front() <= c - cw) {\n        q.pop_front();\n      }\n      while (!q.empty()\
    \ && a[r][q.back()] <= a[r][c]) {\n        q.pop_back();\n      }\n      q.push_back(c);\n\
    \      if (c + 1 >= cw) {\n        horizontal[r][c + 1 - cw] = a[r][q.front()];\n\
    \      }\n    }\n  }\n  std::int64_t sum = 0;\n  for (int c = 0; c < z; ++c) {\n\
    \    std::deque<int> q;\n    for (int r = 0; r < h; ++r) {\n      while (!q.empty()\
    \ && q.front() <= r - rh) {\n        q.pop_front();\n      }\n      while (!q.empty()\
    \ && horizontal[q.back()][c] <= horizontal[r][c]) {\n        q.pop_back();\n \
    \     }\n      q.push_back(r);\n      if (r + 1 >= rh) {\n        out[r + 1 -\
    \ rh][c] = horizontal[q.front()][c];\n        sum += out[r + 1 - rh][c];\n   \
    \   }\n    }\n  }\n  return {std::move(out), sum};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WindowMaximumRaster.hpp
  requiredBy:
  - tests/sequence_grid2_31.cpp
  - tests/sequence_grid2_31_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WindowMaximumRaster.hpp
layout: document
title: "\u5168\u3066\u306E\u56FA\u5B9A\u5BF8\u6CD5\u306E\u7A93\u306B\u5BFE\u3059\u308B\
  \u6700\u5927\u5024\u76E4\u3068\u7DCF\u548C"
---

整数盤と窓の高さ・幅に対し、窓を全ての有効な左上位置へ平行移動したときの最大値を並べた盤と、それらの総和を求める。

## API

`window_maximum_raster(matrix,rows,cols)`。窓が盤より大きければ空盤・総和0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WindowMaximumRaster.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=window_maximum_raster({{4,0,7},{1,2,3}},2,2); assert(v.sum==11 && v.values[0][0]==4);
}
~~~
{% endraw %}

## 正当性

水平の幅だけの最大値を求め、その結果の各列で垂直の高さだけの最大値を求めれば矩形全体の最大に等しい。単調キューの添字は各走査で高々一度しか出入りしない。

## 計算量・制約

時間・空間ともに $O(HW)$。
