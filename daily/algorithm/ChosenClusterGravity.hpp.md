---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChosenClusterGravity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChosenClusterGravity.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ChosenClusterGravity.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ChosenClusterGravity.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChosenClusterGravity.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ChosenClusterResult {\n  Bits board;\n  std::vector<int> removed;\n\
    };\ninline ChosenClusterResult chosen_cluster_gravity(Bits a, const std::vector<Cell>\
    \ &moves) {\n  auto [h, w] = detail::shape(a);\n  std::vector<int> cnt;\n  for\
    \ (auto s : moves) {\n    cnt.push_back(0);\n    if (s.r < 0 || s.c < 0 || s.r\
    \ >= h || s.c >= w || a[s.r][s.c] == '.') {\n      continue;\n    }\n    char\
    \ color = a[s.r][s.c];\n    std::vector<int> q{s.r * w + s.c};\n    std::vector<bool>\
    \ seen(h * w);\n    seen[q[0]] = true;\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n      for (int d = 0; d < 4; ++d) {\n        int r = q[i] / w + detail::dr[d],\
    \ c = q[i] % w + detail::dc[d];\n        if (r >= 0 && r < h && c >= 0 && c <\
    \ w && a[r][c] == color && !seen[r * w + c]) {\n          seen[r * w + c] = true;\n\
    \          q.push_back(r * w + c);\n        }\n      }\n    }\n    if (q.size()\
    \ < 2) {\n      continue;\n    }\n    cnt.back() = q.size();\n    for (int p :\
    \ q) {\n      a[p / w][p % w] = '.';\n    }\n    Bits b(h, std::string(w, '.'));\n\
    \    int dest = 0;\n    for (int c = 0; c < w; ++c) {\n      int pos = h;\n  \
    \    for (int r = h - 1; r >= 0; --r) {\n        if (a[r][c] != '.') {\n     \
    \     b[--pos][dest] = a[r][c];\n        }\n      }\n      if (pos < h) {\n  \
    \      ++dest;\n      }\n    }\n    a.swap(b);\n  }\n  return {std::move(a), std::move(cnt)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChosenClusterGravity.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChosenClusterGravity.hpp
layout: document
title: "\u9078\u3093\u3060\u540C\u5024\u6210\u5206\u3092\u6D88\u3057\u3066\u4E0B\u8A70\
  \u3081\u30FB\u5DE6\u8A70\u3081\u3059\u308B\u6307\u793A\u5217\u3092\u518D\u751F\u3059\
  \u308B"
---

文字盤で指定座標を順に選ぶ。同じ値の四連結成分が2個以上なら除去し、各列を下に詰めて空列を右へ寄せる。孤立・空・盤外指定は無視する。

## API

`chosen_cluster_gravity(board,moves)`。ドットは空。行番号は上から。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChosenClusterGravity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("aab");auto z=chosen_cluster_gravity(b,{{0,0}});assert(z.board[0]=="b..");
}
~~~
{% endraw %}

## 正当性

選択セルの四連結成分を列挙してから消去する。残存セルの列内の順と非空列の左右順を保った安定圧縮が、二つの重力規則に対応する。

## 計算量・制約

セル数 $V$、指示数 $Q$ に対し時間 $O((Q+1)V)$、空間 $O(V+Q)$。
