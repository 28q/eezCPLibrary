---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousSlidingPiecePlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousSlidingPiecePlans.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SimultaneousSlidingPiecePlans.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousSlidingPiecePlans.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousSlidingPiecePlans.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline int simultaneous_sliding_piece_plans(const\
    \ std::vector<std::string> &pieces,\n                                        \
    \    const std::vector<Cell> &start) {\n  int n = pieces.size();\n  if (n > 4\
    \ || start.size() != pieces.size()) {\n    throw std::invalid_argument(\"piece\
    \ count\");\n  }\n  using Path = std::array<Cell, 8>;\n  std::vector<std::vector<Path>>\
    \ paths(n);\n  for (int i = 0; i < n; ++i) {\n    auto s = start[i];\n    if (s.r\
    \ < 0 || s.r >= 8 || s.c < 0 || s.c >= 8 ||\n        std::find(start.begin(),\
    \ start.begin() + i, s) != start.begin() + i) {\n      throw std::invalid_argument(\"\
    position\");\n    }\n    auto &v = paths[i];\n    Path stay;\n    stay.fill(s);\n\
    \    v.push_back(stay);\n    if (pieces[i] != \"queen\" && pieces[i] != \"rook\"\
    \ && pieces[i] != \"bishop\") {\n      throw std::invalid_argument(\"piece\");\n\
    \    }\n    for (int dr = -1; dr <= 1; ++dr) {\n      for (int dc = -1; dc <=\
    \ 1; ++dc) {\n        if (!dr && !dc) {\n          continue;\n        }\n    \
    \    if ((dr && dc && pieces[i] == \"rook\") || ((!dr || !dc) && pieces[i] ==\
    \ \"bishop\")) {\n          continue;\n        }\n        for (int len = 1; len\
    \ < 8; ++len) {\n          int r = s.r + dr * len, c = s.c + dc * len;\n     \
    \     if (r < 0 || r >= 8 || c < 0 || c >= 8) {\n            break;\n        \
    \  }\n          Path p;\n          for (int t = 0; t < 8; ++t) {\n           \
    \ p[t] = {s.r + dr * std::min(t, len), s.c + dc * std::min(t, len)};\n       \
    \   }\n          v.push_back(p);\n        }\n      }\n    }\n  }\n  std::array<const\
    \ Path *, 4> chosen{};\n  auto dfs = [&](auto &&self, int i) -> int {\n    if\
    \ (i == n) {\n      return 1;\n    }\n    int ans = 0;\n    for (auto &p : paths[i])\
    \ {\n      bool ok = true;\n      for (int j = 0; j < i && ok; ++j) {\n      \
    \  for (int t = 1; t < 8; ++t) {\n          if ((*chosen[j])[t] == p[t]) {\n \
    \           ok = false;\n            break;\n          }\n        }\n      }\n\
    \      if (ok) {\n        chosen[i] = &p;\n        ans += self(self, i + 1);\n\
    \      }\n    }\n    return ans;\n  };\n  return dfs(dfs, 0);\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SimultaneousSlidingPiecePlans.hpp
  requiredBy:
  - tests/sequence_grid2_33.cpp
  - tests/sequence_grid2_33_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SimultaneousSlidingPiecePlans.hpp
layout: document
title: "\u30C1\u30A7\u30B9\u99D2\u304C\u540C\u3058\u79D2\u306B\u540C\u3058\u30DE\u30B9\
  \u3092\u8E0F\u307E\u306A\u3044\u540C\u6642\u79FB\u52D5\u8A08\u753B\u3092\u6570\u3048\
  \u308B"
---

8×8盤の相異なる開始マスにルーク・ビショップ・クイーンを高々4個置く。各駒は1方向の任意の到達マスを選び、毎秒1マス進んで以後留まる。同じ整数時刻に同じマスにいない選び方を数える。

## API

`simultaneous_sliding_piece_plans(pieces,starts)`。駒は rook, bishop, queen、0始まり。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousSlidingPiecePlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto n=simultaneous_sliding_piece_plans({"rook"},{{0,0}}); assert(n==15);
}
~~~
{% endraw %}

## 正当性

各駒の一意な行先ごとに0〜7秒の位置を列挙する。それ以降は全員停止しているため、組合せ追加時に各既決駒との8時刻を照合すれば全衝突をちょうど検出できる。

## 計算量・制約

駒数 $P\le4$、候補数上限28。時間 $O(8P\cdot28^P)$、補助空間 $O(8\cdot28P)$。
