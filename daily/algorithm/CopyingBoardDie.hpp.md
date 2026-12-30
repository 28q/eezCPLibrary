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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CopyingBoardDie.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CopyingBoardDie.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CopyingBoardDie.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CopyingBoardDie.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CopyingBoardDie.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <string_view>\nnamespace eez::daily::board {\nstruct CopyingDieState\
    \ {\n  Matrix board;\n  Cell position;\n  std::array<std::int32_t, 6> faces;\n\
    \  std::vector<std::int32_t> tops;\n};\ninline CopyingDieState copying_board_die(Matrix\
    \ board, Cell p, std::string_view commands,\n                                \
    \         std::array<std::int32_t, 6> faces = {}) {\n  auto [h, w] = detail::shape(board);\n\
    \  if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {\n    throw std::invalid_argument(\"\
    start\");\n  }\n  std::vector<std::int32_t> tops;\n  for (char ch : commands)\
    \ {\n    auto d = std::string_view(\"URDL\").find(ch);\n    if (d >= 4) {\n  \
    \    throw std::invalid_argument(\"command\");\n    }\n    int r = p.r + detail::dr[d],\
    \ c = p.c + detail::dc[d];\n    if (r < 0 || r >= h || c < 0 || c >= w) {\n  \
    \    continue;\n    }\n    p = {r, c};\n    auto [a, b, n, s, l, e] = faces;\n\
    \    if (d == 0) {\n      faces = {s, n, a, b, l, e};\n    }\n    if (d == 1)\
    \ {\n      faces = {l, e, n, s, b, a};\n    }\n    if (d == 2) {\n      faces\
    \ = {n, s, b, a, l, e};\n    }\n    if (d == 3) {\n      faces = {e, l, n, s,\
    \ a, b};\n    }\n    if (board[r][c] == 0) {\n      board[r][c] = faces[1];\n\
    \    } else {\n      faces[1] = board[r][c];\n      board[r][c] = 0;\n    }\n\
    \    tops.push_back(faces[0]);\n  }\n  return {std::move(board), p, faces, std::move(tops)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CopyingBoardDie.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CopyingBoardDie.hpp
layout: document
title: "\u7ACB\u65B9\u4F53\u306E\u9762\u306E\u56DE\u8EE2\u3068\u30BB\u30EB\u30FB\u5E95\
  \u9762\u306E\u5024\u4EA4\u63DB\u306E\u30B7\u30DF\u30E5\u30EC\u30FC\u30B7\u30E7\u30F3"
---

盤上の数入りサイコロを指示どおり転がす。移動先が0なら底面の値を書き込み、0でなければセル値を底面に写してセルを0にする。各有効移動後の上面と最終状態を求める。

## API

`copying_board_die(a,start,commands,faces={})`。URDL、盤外移動は無視。facesは順に上・下・北・南・西・東。初期はすべて0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CopyingBoardDie.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=copying_board_die({{1,7,0}},{0,0},"RRLL");
    assert((x.tops==std::vector<std::int32_t>{0,0,0,0}&&x.board[0][1]==7));
}
~~~
{% endraw %}

## 正当性

サイコロの各向きに対する面の置換を一歩ずつ適用する。座標の更新と底面の転写は盤内への移動時だけ行う。面の値は転写されうるので固定された姿勢だけでは状態を表せない。

## 計算量・制約

指示長 $T$ に対し時間 $O(H+T)$（入力盤をコピーする場合 $O(HW+T)$）、領域 $O(HW+T)$（出力込み）。
