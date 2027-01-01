---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RookBishopQueenCapture.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookBishopQueenCapture.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RookBishopQueenCapture.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RookBishopQueenCapture.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookBishopQueenCapture.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct AlliedChessMove {\n  bool rook;\n  Cell to;\n};\ninline std::vector<AlliedChessMove>\
    \ rook_bishop_queen_capture(Cell r, Cell b, Cell q) {\n  for (Cell v : {r, b,\
    \ q}) {\n    if (v.r < 0 || v.r > 7 || v.c < 0 || v.c > 7) {\n      throw std::out_of_range(\"\
    board\");\n    }\n  }\n  if (r == b || r == q || b == q) {\n    throw std::invalid_argument(\"\
    occupied\");\n  }\n  auto legal = [](Cell a, Cell p, Cell obstacle, bool rook)\
    \ {\n    int dr = p.r - a.r, dc = p.c - a.c;\n    if ((!dr && !dc) || p == obstacle)\
    \ {\n      return false;\n    }\n    if (rook ? (dr != 0 && dc != 0) : (std::abs(dr)\
    \ != std::abs(dc))) {\n      return false;\n    }\n    int nr = (dr > 0) - (dr\
    \ < 0), nc = (dc > 0) - (dc < 0);\n    for (Cell v{a.r + nr, a.c + nc}; v != p;\
    \ v = {v.r + nr, v.c + nc}) {\n      if (v == obstacle) {\n        return false;\n\
    \      }\n    }\n    return true;\n  };\n  auto final = [&](Cell x, Cell y) ->\
    \ std::optional<AlliedChessMove> {\n    if (legal(x, q, y, true)) {\n      return\
    \ AlliedChessMove{true, q};\n    }\n    if (legal(y, q, x, false)) {\n      return\
    \ AlliedChessMove{false, q};\n    }\n    return {};\n  };\n  if (auto v = final(r,\
    \ b)) {\n    return {*v};\n  }\n  for (bool rook : {true, false}) {\n    for (int\
    \ i = 0; i < 8; ++i) {\n      for (int j = 0; j < 8; ++j) {\n        Cell t{i,\
    \ j};\n        if (legal(rook ? r : b, t, rook ? b : r, rook)) {\n          auto\
    \ v = final(rook ? t : r, rook ? b : t);\n          if (v) {\n            return\
    \ {{rook, t}, *v};\n          }\n        }\n      }\n    }\n  }\n  throw std::logic_error(\"\
    capture within two\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RookBishopQueenCapture.hpp
  requiredBy:
  - tests/sequence_grid2_42.cpp
  - tests/sequence_grid2_42_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RookBishopQueenCapture.hpp
layout: document
title: "\u5473\u65B9\u306E\u30EB\u30FC\u30AF\u30FB\u30D3\u30B7\u30E7\u30C3\u30D7\u3067\
  \u9759\u6B62\u3057\u305F\u30AF\u30A4\u30FC\u30F3\u3092\u53D6\u308B\u6700\u5C11\u624B\
  \u6570\u3092\u6C42\u3081\u308B"
---

8×8盤の異なる三セルに味方ルーク、味方ビショップ、静止した目標クイーンを置く。自陣の一駒だけを一手で動かし、駒越えせず目標を取る最少手数と手順を求める。

## API

`rook_bishop_queen_capture(rook,bishop,queen)`。味方同士は捕獲せず、敵は反撃しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookBishopQueenCapture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rook_bishop_queen_capture({0,0},{1,1},{0,7});assert(z.size()==1 && z[0].rook);
}
~~~
{% endraw %}

## 正当性

直接届く味方駒があれば1手。そうでなければ全合法な1手目を試して二手目の直接捕獲を確認する。ルークは二つの直角経由点から到達でき、同一直線上で味方が妨げる場合は先にその駒を線外へ動かせるため二手で足りる。

## 計算量・制約

8×8固定で時間・空間 $O(1)$。
