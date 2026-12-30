---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StraightArchipelagoSpanning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightArchipelagoSpanning.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StraightArchipelagoSpanning.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StraightArchipelagoSpanning.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightArchipelagoSpanning.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/KruskalForest.hpp\"\
    \nnamespace eez::daily::board {\nstruct ArchipelagoPlan {\n  std::int64_t length;\n\
    \  std::vector<std::pair<Cell, Cell>> bridges;\n};\ninline std::optional<ArchipelagoPlan>\
    \ straight_archipelago_spanning(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  int n = h * w, islands = 0;\n  std::vector<int> lab(n, -1), q;\n  for (int\
    \ s = 0; s < n; ++s) {\n    if (a[s / w][s % w] == '1' && lab[s] < 0) {\n    \
    \  q.assign(1, s);\n      lab[s] = islands;\n      for (std::size_t k = 0; k <\
    \ q.size(); ++k) {\n        int i = q[k];\n        for (int d = 0; d < 4; ++d)\
    \ {\n          int r = i / w + detail::dr[d], c = i % w + detail::dc[d];\n   \
    \       if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '1' && lab[r * w\
    \ + c] < 0) {\n            lab[r * w + c] = islands;\n            q.push_back(r\
    \ * w + c);\n          }\n        }\n      }\n      ++islands;\n    }\n  }\n \
    \ ArchipelagoPlan out{0, {}};\n  if (islands <= 1) {\n    return out;\n  }\n \
    \ std::vector<eez::daily::KruskalEdge> e;\n  std::vector<std::pair<Cell, Cell>>\
    \ witness;\n  auto line = [&](int start, int step, int len) {\n    int prev =\
    \ -1;\n    for (int j = 0; j < len; ++j) {\n      int i = start + j * step;\n\
    \      if (lab[i] < 0) {\n        continue;\n      }\n      if (prev >= 0 && j\
    \ - prev >= 3) {\n        int p = start + prev * step;\n        if (lab[p] !=\
    \ lab[i]) {\n          e.push_back({lab[p], lab[i], j - prev - 1});\n        \
    \  witness.push_back({{p / w, p % w}, {i / w, i % w}});\n        }\n      }\n\
    \      prev = j;\n    }\n  };\n  for (int r = 0; r < h; ++r) {\n    line(r * w,\
    \ 1, w);\n  }\n  for (int c = 0; c < w; ++c) {\n    line(c, w, h);\n  }\n  auto\
    \ forest = eez::daily::kruskal_forest(islands, e);\n  if (forest.components !=\
    \ 1) {\n    return std::nullopt;\n  }\n  for (int x : forest.edge_ids) {\n   \
    \ out.length += e[x].weight;\n    out.bridges.push_back(witness[x]);\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/StraightArchipelagoSpanning.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StraightArchipelagoSpanning.hpp
layout: document
title: "\u56DB\u9023\u7D50\u6210\u5206\u9593\u306E\u9577\u30552\u4EE5\u4E0A\u306E\u76F4\
  \u7DDA\u8FBA\u306B\u3088\u308B\u6700\u5C0F\u5168\u57DF\u6728"
---

陸の四連結成分を島とする。橋は同じ行か列の二島間の海だけをまっすぐ通り、少なくとも2マスの海を渡る。交差地点で乗り換えない条件で全島を結ぶ橋の最少総長と実際の橋を求める。

## API

`straight_archipelago_spanning(land)`。海だけなら空の計画。交差する橋があっても互いに干渉しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StraightArchipelagoSpanning.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=straight_archipelago_spanning({"1001"}); assert(v && v->length==2 && v->bridges.size()==1);
}
~~~
{% endraw %}

## 正当性

島をラベル付けして各行・列の連続した海区間を走査する。有効な直線橋は両端に異なる島がある長さ2以上の区間と一致する。この多重グラフの最小全域木が最小橋長を与える。

## 計算量・制約

$S=HW$、候補橋数 $B$ として時間 $O(S+B\log(B+1))$、空間 $O(S+B)$。
