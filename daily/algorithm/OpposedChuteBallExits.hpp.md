---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OpposedChuteBallExits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpposedChuteBallExits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OpposedChuteBallExits.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OpposedChuteBallExits.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpposedChuteBallExits.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<int> opposed_chute_ball_exits(const Matrix &a) {\n  auto\
    \ [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  std::vector<int> below(w), cur(w);\n  for (int j = 0; j < w;\
    \ ++j) {\n    below[j] = j;\n  }\n  for (int i = h - 1; i >= 0; --i) {\n    for\
    \ (int j = 0; j < w; ++j) {\n      auto d = a[i][j];\n      if (d != 1 && d !=\
    \ -1) {\n        throw std::invalid_argument(\"slope\");\n      }\n      int k\
    \ = j + d;\n      cur[j] = k >= 0 && k < w && a[i][k] == d ? below[k] : -1;\n\
    \    }\n    cur.swap(below);\n  }\n  return below;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OpposedChuteBallExits.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OpposedChuteBallExits.hpp
layout: document
title: "\u5404\u884C\u306E\u96A3\u63A5\u65B9\u5411\u4E00\u81F4\u3067\u5B9A\u307E\u308B\
  \u5217\u9077\u79FB\u306E\u6700\u7D42\u5230\u9054\u5217"
---

すべてのセルに左または右へ傾いた斜板がある。上端の各列に球を入れる。斜板の向く側が壁、または隣の斜板とV字を作るなら球は詰まり、それ以外なら隣の列へ移って一段下に落ちる。各球の出口を求める。

## API

`opposed_chute_ball_exits(a)`。各値は−1（左）または+1（右）。行と列は正。固定盤を変更しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OpposedChuteBallExits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((opposed_chute_ball_exits({{1,1,-1,-1}})==std::vector<int>{1,-1,-1,2}));
}
~~~
{% endraw %}

## 正当性

最下行より下での出口は現在列自身。あるセルから隣列へ抜けられるなら、その一段下の出口を使う。抜けられなければ −1 として、下から上へ合成する。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。
