---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowClearingDuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowClearingDuel.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoRowClearingDuel.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowClearingDuel.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowClearingDuel.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ClearingDuel {\n  std::int64_t second_score;\n  int first_down, second_down;\n\
    };\ninline ClearingDuel two_row_clearing_duel(const Matrix &g) {\n  auto [h, w]\
    \ = detail::shape(g);\n  if (h != 2 || !w) {\n    throw std::invalid_argument(\"\
    two nonempty rows\");\n  }\n  for (auto &row : g) {\n    for (auto x : row) {\n\
    \      if (x < 0) {\n        throw std::invalid_argument(\"negative score\");\n\
    \      }\n    }\n  }\n  std::int64_t upper = 0, lower = 0;\n  for (int x : g[0])\
    \ {\n    upper += x;\n  }\n  ClearingDuel best{std::numeric_limits<std::int64_t>::max(),\
    \ 0, 0};\n  for (int c = 0; c < w; ++c) {\n    upper -= g[0][c];\n    auto score\
    \ = std::max(upper, lower);\n    if (score < best.second_score) {\n      best\
    \ = {score, c, upper >= lower ? w - 1 : 0};\n    }\n    lower += g[1][c];\n  }\n\
    \  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRowClearingDuel.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRowClearingDuel.hpp
layout: document
title: "\u4E8C\u6BB5\u306E\u9053\u3092\u5148\u624B\u304C\u6D88\u3057\u305F\u5F8C\u306E\
  \u5F8C\u624B\u306E\u6700\u5927\u5F97\u70B9\u3092\u6291\u3048\u308B"
---

非負得点の2行盤で、先手と後手が順に左上から右下まで右・下に歩く。先手は自分が通った得点を0にし、後手は通った残存得点を集める。先手が後手の最大得点を最小にする値と両者の最善経路を求める。

## API

`two_row_clearing_duel(g)`。2行、1列以上、得点は非負。二つの下移動列がそれぞれの経路を完全に定める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRowClearingDuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=two_row_clearing_duel({{2,5,4},{1,5,1}});
    assert(a.second_score==4&&a.first_down==1);
}
~~~
{% endraw %}

## 正当性

先手が列 c で折れると上段右側と下段左側だけが残る。後手は両方には行けないが、非負得点なので右端または左端で折れることによりいずれか一方を全て取れる。各 c の大きい側を比較して最小化する。

## 計算量・制約

時間 $O(W)$、追加領域 $O(1)$。
