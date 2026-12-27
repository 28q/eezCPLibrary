---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCellEmblemRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleCellEmblemRepair.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleCellEmblemRepair.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCellEmblemRepair.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleCellEmblemRepair.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct EmblemRepair {\n  int before = 0, best =\
    \ 0;\n  std::optional<std::pair<Cell, char>> edit;\n};\ninline EmblemRepair single_cell_emblem_repair(const\
    \ Bits &b, const Bits &motif) {\n  auto [h, w] = detail::shape(b);\n  if (detail::shape(motif)\
    \ != detail::Shape{2, 2}) {\n    throw std::invalid_argument(\"2x2 motif\");\n\
    \  }\n  int n = h * w;\n  std::array<char, 4> p{motif[0][0], motif[0][1], motif[1][0],\
    \ motif[1][1]};\n  std::vector<std::array<int, 4>> gain(n);\n  std::vector<int>\
    \ loss(n);\n  EmblemRepair ans;\n  for (int r = 0; r + 1 < h; ++r) {\n    for\
    \ (int c = 0; c + 1 < w; ++c) {\n      int diff = 0, which = 0;\n      for (int\
    \ j = 0; j < 4; ++j) {\n        if (b[r + j / 2][c + j % 2] != p[j]) {\n     \
    \     ++diff;\n          which = j;\n        }\n      }\n      if (!diff) {\n\
    \        ++ans.before;\n        for (int j = 0; j < 4; ++j) {\n          ++loss[(r\
    \ + j / 2) * w + c + j % 2];\n        }\n      }\n      if (diff == 1) {\n   \
    \     int id = (r + which / 2) * w + c + which % 2;\n        for (int j = 0; j\
    \ < 4; ++j) {\n          if (p[j] == p[which]) {\n            ++gain[id][j];\n\
    \          }\n        }\n      }\n    }\n  }\n  ans.best = ans.before;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (int j = 0; j < 4; ++j) {\n      int v =\
    \ ans.before - loss[i] + gain[i][j];\n      if (p[j] != b[i / w][i % w] && v >\
    \ ans.best) {\n        ans.best = v;\n        ans.edit = std::pair{Cell{i / w,\
    \ i % w}, p[j]};\n      }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleCellEmblemRepair.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleCellEmblemRepair.hpp
layout: document
title: "\u4E00\u30DE\u30B9\u3060\u3051\u5857\u308A\u66FF\u3048\u3066 2\xD72 \u7D0B\
  \u7AE0\u306E\u51FA\u73FE\u3092\u6700\u591A\u306B\u3059\u308B"
---

文字盤と 2×2 の紋章に対し、一マスを一文字に変えるか何もせず、完全一致する窓の数を最大化する。重なる出現も別々に数える。

## API

`single_cell_emblem_repair(board,motif)`。元のままが最適なら edit は空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleCellEmblemRepair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=single_cell_emblem_repair({"AB","XD"},{"AB","CD"}); assert(v.before==0 && v.best==1 && v.edit);
}
~~~
{% endraw %}

## 正当性

変更で失うのは変更点を含む一致窓だけであり、得るのは不一致位置がそこだけで要求文字が変更後と一致する窓だけである。窓ごとにこの損得を足す。

## 計算量・制約

時間・空間 $O(HW)$。変更後の候補は紋章の高々4文字。
