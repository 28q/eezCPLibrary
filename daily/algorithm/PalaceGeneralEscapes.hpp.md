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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PalaceGeneralEscapes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalaceGeneralEscapes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PalaceGeneralEscapes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PalaceGeneralEscapes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalaceGeneralEscapes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PalacePiece {\n  char type;\n  Cell at;\n};\ninline std::vector<Cell>\
    \ palace_general_escapes(Cell s, const std::vector<PalacePiece> &red) {\n  if\
    \ (s.r < 0 || s.r > 2 || s.c < 3 || s.c > 5) {\n    throw std::invalid_argument(\"\
    palace\");\n  }\n  Bits a(10, std::string(9, '.'));\n  Cell king{-1, -1};\n  for\
    \ (auto z : red) {\n    auto p = z.at;\n    if (p.r < 0 || p.r >= 10 || p.c <\
    \ 0 || p.c >= 9 || p == s || a[p.r][p.c] != '.' ||\n        std::string(\"GRCH\"\
    ).find(z.type) == std::string::npos) {\n      throw std::invalid_argument(\"red\"\
    );\n    }\n    if (z.type == 'G') {\n      if (king.r >= 0 || p.r < 7 || p.c <\
    \ 3 || p.c > 5) {\n        throw std::invalid_argument(\"red general\");\n   \
    \   }\n      king = p;\n    }\n    a[p.r][p.c] = z.type;\n  }\n  if (king.r <\
    \ 0) {\n    throw std::invalid_argument(\"missing red general\");\n  }\n  auto\
    \ between = [&](Cell p, Cell q) {\n    if (p.r != q.r && p.c != q.c) {\n     \
    \ return -1;\n    }\n    int dr = (q.r > p.r) - (q.r < p.r), dc = (q.c > p.c)\
    \ - (q.c < p.c), n = 0;\n    for (int r = p.r + dr, c = p.c + dc; r != q.r ||\
    \ c != q.c; r += dr, c += dc) {\n      n += a[r][c] != '.';\n    }\n    return\
    \ n;\n  };\n  std::vector<Cell> out;\n  if (s.c == king.c && between(s, king)\
    \ == 0) {\n    out.push_back(king);\n  }\n  for (int d = 0; d < 4; ++d) {\n  \
    \  Cell q{s.r + detail::dr[d], s.c + detail::dc[d]};\n    if (q.r < 0 || q.r >\
    \ 2 || q.c < 3 || q.c > 5) {\n      continue;\n    }\n    char captured = a[q.r][q.c];\n\
    \    a[q.r][q.c] = '.';\n    bool safe = true;\n    for (auto z : red) {\n   \
    \   auto p = z.at;\n      if (p == q) {\n        continue;\n      }\n      int\
    \ dr = q.r - p.r, dc = q.c - p.c;\n      if (z.type == 'H') {\n        if (std::abs(dr)\
    \ * std::abs(dc) == 2 && a[p.r + dr / 2][p.c + dc / 2] == '.') {\n          safe\
    \ = false;\n        }\n      } else {\n        int n = between(p, q);\n      \
    \  if ((z.type == 'G' && dc == 0 && n == 0) || (z.type == 'R' && n == 0) ||\n\
    \            (z.type == 'C' && n == 1)) {\n          safe = false;\n        }\n\
    \      }\n    }\n    a[q.r][q.c] = captured;\n    if (safe) {\n      out.push_back(q);\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PalaceGeneralEscapes.hpp
  requiredBy:
  - tests/sequence_grid2_40_samples.cpp
  - tests/sequence_grid2_40.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PalaceGeneralEscapes.hpp
layout: document
title: "\u8C61\u68CB\u306E\u738B\u624B\u5C40\u9762\u3067\u9ED2\u5C06\u304C\u9003\u3052\
  \u3089\u308C\u308B\u5408\u6CD5\u624B\u3092\u5217\u6319\u3059\u308B"
---

象棋の上側九宮に黒将一個、他方の将と車・砲・馬だけの赤駒を置く。王手から逃れる黒将の移動先（駒を取る手と飛将を含む）をすべて求める。

## API

`palace_general_escapes(black,red)`。0始まり10行9列、黒九宮は行0..2・列3..5。赤駒はG,R,C,H。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalaceGeneralEscapes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<PalacePiece> r; r.push_back({'G',{9,4}}); r.push_back({'R',{5,3}}); assert(palace_general_escapes({0,3},r).empty());
}
~~~
{% endraw %}

## 正当性

到達候補は九宮内の直交隣または同一列を妨げなく見通した相手将。候補点の赤駒を盤から外した後、車・飛将は遮蔽物0、砲は1、馬は馬脚の空きで利きを判定する。

## 計算量・制約

盤の大きさは固定。駒数 $P$ に対して時間 $O(P)$、出力は最大5手。チェック済み終盤局面の専用API。
