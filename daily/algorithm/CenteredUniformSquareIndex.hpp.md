---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CenteredUniformSquareIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CenteredUniformSquareIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CenteredUniformSquareIndex.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CenteredUniformSquareIndex.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CenteredUniformSquareIndex.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix centered_uniform_square_index(const Bits &g) {\n  auto [h,\
    \ w] = detail::shape(g);\n  Matrix z(h, std::vector<int>(w, -1));\n  std::vector<int>\
    \ q;\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n   \
    \   bool edge = false;\n      for (int i = r - 1; i <= r + 1; ++i) {\n       \
    \ for (int j = c - 1; j <= c + 1; ++j) {\n          if (i < 0 || i >= h || j <\
    \ 0 || j >= w || g[i][j] != g[r][c]) {\n            edge = true;\n          }\n\
    \        }\n      }\n      if (edge) {\n        z[r][c] = 1;\n        q.push_back(r\
    \ * w + c);\n      }\n    }\n  }\n  for (std::size_t p = 0; p < q.size(); ++p)\
    \ {\n    int r = q[p] / w, c = q[p] % w;\n    for (int i = std::max(0, r - 1);\
    \ i <= std::min(h - 1, r + 1); ++i) {\n      for (int j = std::max(0, c - 1);\
    \ j <= std::min(w - 1, c + 1); ++j) {\n        if (g[i][j] == g[r][c] && z[i][j]\
    \ < 0) {\n          z[i][j] = z[r][c] + 2;\n          q.push_back(i * w + j);\n\
    \        }\n      }\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CenteredUniformSquareIndex.hpp
  requiredBy:
  - tests/sequence_grid2_40_samples.cpp
  - tests/sequence_grid2_40.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CenteredUniformSquareIndex.hpp
layout: document
title: "\u5404\u30BB\u30EB\u3092\u4E2D\u5FC3\u3068\u3059\u308B\u6700\u5927\u306E\u5358\
  \u8272\u6B63\u65B9\u5F62\u3092\u524D\u8A08\u7B97\u3059\u308B"
---

文字格子の各セルを中心として盤内に収まる、すべて同じ文字からなる最大の軸平行正方形の奇数辺長を求める。前計算後は中心ごとの回答を参照できる。

## API

`centered_uniform_square_index(board)` は辺長の行列を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CenteredUniformSquareIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b(3,std::string(3,'a')); assert(centered_uniform_square_index(b)[1][1]==3);
}
~~~
{% endraw %}

## 正当性

盤外または異色セルと八近傍で接するセルは半径0までしか取れない。これらから同色八近傍で多点BFSした距離が境界までのチェビシェフ距離、すなわち最大半径となる。

## 計算量・制約

前計算時間・空間 $O(HW)$、各参照 $O(1)$。
