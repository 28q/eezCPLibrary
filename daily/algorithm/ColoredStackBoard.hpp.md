---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredStackBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredStackBoard.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColoredStackBoard.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredStackBoard.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredStackBoard.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct StackPawn {\n  Cell at;\n  int direction;\n};\ninline std::optional<std::pair<int,\
    \ int>>\ncolored_stack_board(const Matrix &colors, std::vector<StackPawn> pieces,\
    \ int round_limit) {\n  auto [h, w] = detail::shape(colors);\n  if (round_limit\
    \ < 0 || pieces.size() > static_cast<std::size_t>(h * w)) {\n    throw std::invalid_argument(\"\
    piece/round count\");\n  }\n  std::vector<std::vector<int>> stacks(h * w);\n \
    \ for (auto const &row : colors) {\n    for (int v : row) {\n      if (v < 0 ||\
    \ v > 2) {\n        throw std::invalid_argument(\"floor\");\n      }\n    }\n\
    \  }\n  auto inside = [&](Cell c) { return c.r >= 0 && c.r < h && c.c >= 0 &&\
    \ c.c < w; };\n  for (int p = 0; p < static_cast<int>(pieces.size()); ++p) {\n\
    \    auto s = pieces[p];\n    if (!inside(s.at) || s.direction < 0 || s.direction\
    \ > 3) {\n      throw std::invalid_argument(\"piece\");\n    }\n    auto &t =\
    \ stacks[s.at.r * w + s.at.c];\n    if (!t.empty()) {\n      throw std::invalid_argument(\"\
    duplicate start\");\n    }\n    t.push_back(p);\n  }\n  if (pieces.size() < 4)\
    \ {\n    return std::nullopt;\n  }\n  for (int tick = 0; tick < round_limit; ++tick)\
    \ {\n    for (int p = 0; p < static_cast<int>(pieces.size()); ++p) {\n      auto\
    \ &s = pieces[p];\n      auto target = [&]() {\n        return Cell{s.at.r + detail::dr[s.direction],\
    \ s.at.c + detail::dc[s.direction]};\n      };\n      auto bad = [&](Cell x) {\
    \ return !inside(x) || colors[x.r][x.c] == 2; };\n      auto t = target();\n \
    \     if (bad(t)) {\n        s.direction ^= 2;\n        t = target();\n      \
    \  if (bad(t)) {\n          continue;\n        }\n      }\n      auto &src = stacks[s.at.r\
    \ * w + s.at.c];\n      auto &dst = stacks[t.r * w + t.c];\n      auto it = std::find(src.begin(),\
    \ src.end(), p);\n      if (colors[t.r][t.c] == 1) {\n        std::reverse(it,\
    \ src.end());\n      }\n      for (auto j = it; j != src.end(); ++j) {\n     \
    \   pieces[*j].at = t;\n        dst.push_back(*j);\n      }\n      src.erase(it,\
    \ src.end());\n      if (dst.size() >= 4) {\n        return std::pair{tick + 1,\
    \ p};\n      }\n    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColoredStackBoard.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColoredStackBoard.hpp
layout: document
title: "\u30BB\u30EB\u5C5E\u6027\u306B\u5FDC\u3058\u305F\u30B9\u30BF\u30C3\u30AF\u79FB\
  \u52D5\u30FB\u53CD\u8EE2\u306E\u9AD8\u3055\u95BE\u5024\u5230\u9054\u6642\u523B"
---

異なる開始セルの駒を番号順に動かす。駒とその上の山を白ならそのまま、赤なら上下反転して移す。移動先が青または盤外なら、その駒の向きを反転して一度だけ再試行する。

## API

`colored_stack_board(colors,pieces,round_limit)`。色 0,1,2 が白・赤・青。方向は上0・右1・下2・左3。ターンは1始まり、駒番号は0始まり。到達しなければ空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColoredStackBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!colored_stack_board({{0,0}},{{{0,0},1}},10));
}
~~~
{% endraw %}

## 正当性

各セルで駒番号を下から上に並べ、能動駒以降の接尾辞だけを切り離す。着地色の規則を適用して連結し、移動した駒の位置も更新する。積み上げ直後に判定するので、同ターン中に再度動く駒を見落とさない。

## 計算量・制約

セル数 $N$、駒数 $P$、制限 $R$ で時間 $O(N+PR)$、領域 $O(N+P)$。継続中は各山が最大3段なので1手は定数時間。
