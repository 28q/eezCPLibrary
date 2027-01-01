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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteLifeGeneration.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteLifeGeneration.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FiniteLifeGeneration.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteLifeGeneration.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteLifeGeneration.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Bits finite_life_generation(Bits g) {\n  auto [h, w] = detail::bits(g);\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      int\
    \ alive = 0;\n      for (int dr = -1; dr <= 1; ++dr) {\n        for (int dc =\
    \ -1; dc <= 1; ++dc) {\n          if (dr || dc) {\n            int r = i + dr,\
    \ c = j + dc;\n            if (r >= 0 && r < h && c >= 0 && c < w) {\n       \
    \       alive += (g[r][c] - '0') & 1;\n            }\n          }\n        }\n\
    \      }\n      auto &x = g[i][j];\n      bool old = x == '1';\n      if (alive\
    \ == 3 || (old && alive == 2)) {\n        x = char(x + 2);\n      }\n    }\n \
    \ }\n  for (auto &row : g) {\n    for (char &x : row) {\n      x = static_cast<char>('0'\
    \ + (x - '0') / 2);\n    }\n  }\n  return g;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiniteLifeGeneration.hpp
  requiredBy:
  - tests/sequence_grid2_04_samples.cpp
  - tests/sequence_grid2_04.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiniteLifeGeneration.hpp
layout: document
title: "\u4E8C\u5024\u683C\u5B50\u306E\u516B\u8FD1\u508D\u500B\u6570\u306B\u4F9D\u5B58\
  \u3059\u308B\u540C\u6642\u66F4\u65B0\uFF08\u30E9\u30A4\u30D5\u30B2\u30FC\u30E0\uFF09"
---

二値長方形の生きたセルは生きた八近傍が2個または3個のときだけ残り、空きセルはちょうど3個のときに生まれる。外側を常に空として次世代の盤面を求める。

## API

`finite_life_generation(g)`。ビット文字列の行配列を値で受け取り、更新した盤を返す。転送時は `std::move` で入力の領域を再利用できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FiniteLifeGeneration.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((finite_life_generation({"000","111","000"})==Bits{"010","010","010"}));
}
~~~
{% endraw %}

## 正当性

更新中は旧状態を低位ビット、新状態を上位ビットとして同じセルに保持する。全セルを処理し終えてから新状態のみを確定するため、同じ世代内の更新を隣の判定に混ぜない。

## 計算量・制約

時間 $O(HW)$、返す盤以外の追加領域 $O(1)$。幅0では行検査 $O(H)$。
