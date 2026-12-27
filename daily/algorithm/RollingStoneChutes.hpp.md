---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RollingStoneChutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingStoneChutes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RollingStoneChutes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RollingStoneChutes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingStoneChutes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass RollingStoneChutes {\n  Bits g;\n  int h, w;\n  std::vector<std::vector<Cell>>\
    \ cache;\n\npublic:\n  explicit RollingStoneChutes(Bits b) : g(std::move(b)) {\n\
    \    auto s = detail::shape(g);\n    h = s.h;\n    w = s.w;\n    cache.resize(w);\n\
    \    for (auto &row : g) {\n      for (char x : row) {\n        if (x != '.' &&\
    \ x != 'X' && x != 'O') {\n          throw std::invalid_argument(\"chute\");\n\
    \        }\n      }\n    }\n  }\n  const Bits &board() const { return g; }\n \
    \ std::optional<Cell> drop(int col) {\n    if (col < 0 || col >= w) {\n      throw\
    \ std::out_of_range(\"column\");\n    }\n    if (!h || g[0][col] != '.') {\n \
    \     return std::nullopt;\n    }\n    auto &p = cache[col];\n    while (!p.empty()\
    \ && g[p.back().r][p.back().c] != '.') {\n      p.pop_back();\n    }\n    if (p.empty())\
    \ {\n      p.push_back({0, col});\n    }\n    while (true) {\n      auto [r, c]\
    \ = p.back();\n      if (r + 1 == h || g[r + 1][c] == 'X') {\n        g[r][c]\
    \ = 'O';\n        return p.back();\n      }\n      if (g[r + 1][c] == '.') {\n\
    \        p.push_back({r + 1, c});\n        continue;\n      }\n      int next\
    \ = c;\n      for (int dx : {-1, 1}) {\n        int x = c + dx;\n        if (x\
    \ >= 0 && x < w && g[r][x] == '.' && g[r + 1][x] == '.') {\n          next = x;\n\
    \          break;\n        }\n      }\n      if (next == c) {\n        g[r][c]\
    \ = 'O';\n        return p.back();\n      }\n      p.push_back({r + 1, next});\n\
    \    }\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RollingStoneChutes.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RollingStoneChutes.hpp
layout: document
title: "\u56FA\u5B9A\u58C1\u3068\u4E38\u77F3\u306E\u3042\u308B\u843D\u77F3\u76E4\u306B\
  \u5217\u304B\u3089\u77F3\u3092\u8FFD\u52A0\u3059\u308B"
---

指定した列の上端から石を落とす。下が空なら落ち、下が固定壁か盤外なら止まる。下が丸石なら横と斜め下が空いている側へ左優先で転がる。各投入後の停止位置と盤面を求める。

## API

`RollingStoneChutes ch(board); ch.drop(column); ch.board()`。.は空、Xは固定壁、Oは丸石。並行投入はしない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RollingStoneChutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RollingStoneChutes ch({"...","...","..."}); assert((ch.drop(1)==Cell{2,1})); assert((ch.drop(1)==Cell{2,0}));
}
~~~
{% endraw %}

## 正当性

投入列別に前回の下降経路を保存し、塞がれた末尾を取り除く。残った位置まで以前の下降は合法なまま。斜めに入る先が空のまま横だけが新たに石で塞がることはない（その石は真下へ落ちる）。もともと選べなかった優先側が後で空くこともない。

## 計算量・制約

初期化 $O(HW)$。一投入の最悪時間 $O(H)$、保存空間 $O(HW)$。経路の変わらない接頭部分を再走査しない。
