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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDominanceRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicDominanceRounds.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CyclicDominanceRounds.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDominanceRounds.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicDominanceRounds.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CyclicDominanceResult {\n  Matrix board;\n  int changing_rounds;\n\
    };\ninline CyclicDominanceResult cyclic_dominance_rounds(Matrix g, int k, int\
    \ rounds) {\n  auto [h, w] = detail::shape(g);\n  if (k <= 0 || rounds < 0) {\n\
    \    throw std::invalid_argument(\"colors/rounds\");\n  }\n  for (auto &r : g)\
    \ {\n    for (int x : r) {\n      if (x < 0 || x >= k) {\n        throw std::invalid_argument(\"\
    color\");\n      }\n    }\n  }\n  Matrix z = g;\n  int done = 0;\n  for (; done\
    \ < rounds; ++done) {\n    bool change = false;\n    for (int i = 0; i < h; ++i)\
    \ {\n      for (int j = 0; j < w; ++j) {\n        int x = g[i][j], p = x ? x -\
    \ 1 : k - 1;\n        z[i][j] = x;\n        for (int d = 0; d < 4; ++d) {\n  \
    \        int r = i + detail::dr[d], c = j + detail::dc[d];\n          if (r >=\
    \ 0 && r < h && c >= 0 && c < w && g[r][c] == p) {\n            z[i][j] = p;\n\
    \            change |= x != p;\n            break;\n          }\n        }\n \
    \     }\n    }\n    if (!change) {\n      break;\n    }\n    z.swap(g);\n  }\n\
    \  return {std::move(g), done};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicDominanceRounds.hpp
  requiredBy:
  - tests/sequence_grid2_40.cpp
  - tests/sequence_grid2_40_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicDominanceRounds.hpp
layout: document
title: "\u5FAA\u74B0\u3059\u308B\u512A\u5148\u9806\u4F4D\u3067\u96A3\u306E\u30BB\u30EB\
  \u3092\u540C\u6642\u306B\u53D6\u308A\u8FBC\u3080\u76E4\u9762\u3092\u6C42\u3081\u308B"
---

K色の格子で各ラウンドに色iが四近傍の色(i+1) mod Kを塗り替える。全セルの判定はラウンド開始時の盤面を使う。指定回数後の盤面を返す。

## API

`cyclic_dominance_rounds(board,k,rounds)`。ゼロ回、または更新が無い状態で直ちに終了。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicDominanceRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix m(1,std::vector<int>{0,1,2}); auto z=cyclic_dominance_rounds(m,3,1); assert(z.board[0][1]==0 && z.board[0][2]==1);
}
~~~
{% endraw %}

## 正当性

各色を上書きできるのは唯一の直前色のみ。更新前の四隣にその色があるかを見て別の配列に書けば競合する同時更新も一意に決まる。

## 計算量・制約

$T$ ラウンドに対して時間 $O((T+1)HW)$、空間 $O(HW)$。
