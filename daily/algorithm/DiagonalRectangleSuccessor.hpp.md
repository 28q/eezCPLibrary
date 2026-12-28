---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_06_samples.cpp
    title: tests/sequence_grid2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalRectangleSuccessor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalRectangleSuccessor.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DiagonalRectangleSuccessor.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalRectangleSuccessor.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalRectangleSuccessor.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, int> diagonal_rectangle_successor(int h, int w) {\n\
    \  using I = std::int64_t;\n  if (h <= 0 || h >= w || w > 1000000) {\n    throw\
    \ std::invalid_argument(\"wide integer rectangle\");\n  }\n  auto key = [](int\
    \ x, int y) { return std::pair<I, int>{I(x) * x + I(y) * y, x}; };\n  auto target\
    \ = key(h, w), best = key(h, w + 1);\n  std::pair<int, int> out{h, w + 1};\n \
    \ for (int x = 1; key(x, x + 1) <= best; ++x) {\n    int lo = x + 1, hi = 2 *\
    \ w + 2;\n    while (lo < hi) {\n      int m = lo + (hi - lo) / 2;\n      if (key(x,\
    \ m) > target) {\n        hi = m;\n      } else {\n        lo = m + 1;\n     \
    \ }\n    }\n    auto k = key(x, lo);\n    if (k < best) {\n      best = k;\n \
    \     out = {x, lo};\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiagonalRectangleSuccessor.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  - tests/sequence_grid2_06_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiagonalRectangleSuccessor.hpp
layout: document
title: "\u5BFE\u89D2\u7DDA\u9577\u3068\u9AD8\u3055\u306E\u9806\u3067\u6A2A\u9577\u6574\
  \u6570\u9577\u65B9\u5F62\u306E\u76F4\u5F8C\u3092\u6C42\u3081\u308B"
---

正整数の高さと幅を持つ横長長方形を、対角線長、同長なら高さの昇順で並べる。入力長方形の直後の寸法を求める。

## API

`diagonal_rectangle_successor(h,w)`。1 ≤ h < w ≤ 100万。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiagonalRectangleSuccessor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=diagonal_rectangle_successor(1,8);assert(z.first==4&&z.second==7);
}
~~~
{% endraw %}

## 正当性

長方形 (h,w+1) は必ず後にあるためその対角線長が探索上限。各高さxごとに、入力より大きい最小幅を二分探索し、得られた候補の最小キーを採る。平方長を整数で比べるので同長を誤らない。

## 計算量・制約

時間 $O(W\log W)$、空間 $O(1)$。
