---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DominoUnitAdditionPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoUnitAdditionPlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoUnitAdditionPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DominoUnitAdditionPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\nstruct DominoAddition {\n    Cell a, b;\n   \
    \ std::int64_t repeat;\n};\nstruct DominoAdditionPlan {\n    std::int64_t moves;\n\
    \    std::vector<DominoAddition> runs;\n};\n// Add +1 to exactly two edge-adjacent\
    \ cells per move.\ninline std::optional<DominoAdditionPlan> domino_unit_addition_plan(const\
    \ Matrix &p, const Matrix &q) {\n    auto [h, w] = detail::shape(p);\n    if (detail::shape(q)\
    \ != detail::Shape{h, w})\n        return {};\n    int n = h * w;\n    if (n >\
    \ INT32_MAX - 2)\n        throw std::length_error(\"domino flow node limit\");\n\
    \    int s = n, t = n + 1;\n    eez::daily::MaxFlow mf(n + 2);\n    std::int64_t\
    \ odd = 0, even = 0;\n    std::vector<std::pair<std::size_t, std::pair<Cell, Cell>>>\
    \ edges;\n    auto D = [&](int i, int j) { return std::int64_t(q[i][j]) - p[i][j];\
    \ };\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j) {\n\
    \            auto d = D(i, j);\n            if (d < 0)\n                return\
    \ {};\n            if (!d)\n                continue;\n            int id = i\
    \ * w + j;\n            if (((i ^ j) & 1)) {\n                odd += d;\n    \
    \            mf.add_edge(id, t, d);\n            } else {\n                even\
    \ += d;\n                mf.add_edge(s, id, d);\n                for (int k =\
    \ 0; k < 4; ++k) {\n                    int r = i + detail::dr[k], c = j + detail::dc[k];\n\
    \                    if (r >= 0 && c >= 0 && r < h && c < w && D(r, c) > 0) {\n\
    \                        auto e = mf.add_edge(id, r * w + c, std::min(d, D(r,\
    \ c)));\n                        edges.push_back({e, {{i, j}, {r, c}}});\n   \
    \                 }\n                }\n            }\n        }\n    if (even\
    \ != odd || mf.flow(s, t, even) != even)\n        return {};\n    DominoAdditionPlan\
    \ out{even, {}};\n    for (auto [id, pair] : edges) {\n        auto f = mf.edge(id).flow;\n\
    \        if (f)\n            out.runs.push_back({pair.first, pair.second, f});\n\
    \    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/DominoUnitAdditionPlan.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DominoUnitAdditionPlan.hpp
layout: document
title: "\u96A3\u63A5\u4E8C\u30DE\u30B9\u3078\u306E\u540C\u6642\u52A0\u7B97\u3067\u4E00\
  \u81F4\u3055\u305B\u308B"
---

符号付き整数の盤面 $P,Q$ に対し、一手で上下左右に隣接する異なる二セルに同時に $1$ を加え、$Q$ に一致できるかを判定する。

## API

`domino_unit_addition_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<DominoAdditionPlan>`。`moves` は必要手数、`runs` の `{a,b,repeat}` は選ぶ辺と反復数。形や到達条件が合わなければ `nullopt`。同時に二セルを増やすので手数は全増分の半分に固定される。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DominoUnitAdditionPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=domino_unit_addition_plan({{0,0,0}},{{1,2,1}});
    assert(p && p->moves==2);
}
~~~
{% endraw %}

## 判定の根拠

必要増分が負なら不可。盤面を市松に二色化し、黒セルの需要を左、白セルの需要を右に置く。隣接辺に流した整数流量がまさにその辺を使う回数なので、両側の全需要を飽和するフローがあることが必要十分。辺の流量を圧縮手順として取り出す。

## 計算量と契約

セル数 $N=HW$。頂点・辺はともに $O(N)$、一般容量の Dinic を用いる最悪時間 $O(N^3)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
