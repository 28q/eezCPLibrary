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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularNailUnion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularNailUnion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TriangularNailUnion.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularNailUnion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularNailUnion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::int64_t triangular_nail_union(int n,\
    \ const std::vector<std::array<int, 3>> &ts) {\n  if (n < 0 || n > 50000) {\n\
    \    throw std::invalid_argument(\"rows\");\n  }\n  std::vector<std::vector<std::pair<int,\
    \ int>>> starts(n);\n  for (auto [r, c, k] : ts) {\n    if (r < 0 || r >= n ||\
    \ c < 0 || c > r || k < 0 || k >= n - r) {\n      throw std::invalid_argument(\"\
    triangle\");\n    }\n    starts[r].push_back({c, k});\n  }\n  std::vector<int>\
    \ rem(n, -1);\n  std::int64_t ans = 0;\n  for (int r = 0; r < n; ++r) {\n    for\
    \ (int c = r; c >= 0; --c) {\n      rem[c] = std::max({-1, rem[c] - 1, c ? rem[c\
    \ - 1] - 1 : -1});\n    }\n    for (auto [c, k] : starts[r]) {\n      rem[c] =\
    \ std::max(rem[c], k);\n    }\n    for (int c = 0; c <= r; ++c) {\n      ans +=\
    \ rem[c] >= 0;\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TriangularNailUnion.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TriangularNailUnion.hpp
layout: document
title: "\u4E09\u89D2\u683C\u5B50\u306B\u91CD\u306D\u305F\u540C\u5411\u304D\u306E\u6B63\
  \u4E09\u89D2\u5F62\u304C\u8986\u3046\u91D8\u3092\u6570\u3048\u308B"
---

上から r 行目に r+1 個の釘がある。頂点 (r,c)、高さ k の三角形は d 段下の列 c から c+d を覆う。複数の三角形が覆う釘の総数を求める。

## API

`triangular_nail_union(rows, triangles)`。要素は {r,c,k}、0 ≤ k、r+k < rows。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularNailUnion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(triangular_nail_union(4,{{0,0,1},{2,1,0}})==4);
}
~~~
{% endraw %}

## 正当性

被覆があと何段続くかの最大値を持つ。上と左上の値を1減らして伝え、現在地を頂点とする三角形も反映すると、非負の釘だけが覆われる。

## 計算量・制約

三角形数 $M$ として時間 $O(N^2+M)$、空間 $O(N+M)$。
